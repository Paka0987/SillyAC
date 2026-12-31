#include "Fetch.hpp"
#include "Core.hpp"
#include "Link.hpp"
#include "Online.hpp"
#include "Sha256.hpp"

#include <android/log.h>
#include <json.hpp>

#include <algorithm>
#include <array>
#include <atomic>
#include <cctype>
#include <chrono>
#include <fstream>
#include <mutex>
#include <optional>
#include <stdexcept>
#include <thread>
#include <vector>

namespace Silly {
    namespace {
        constexpr int kFormat = 1;
        constexpr std::size_t kLargest = 64u << 20;

        std::string FileName(const nlohmann::json& info, const char* key) {
            const std::string name = info.at(key).get<std::string>();
            const bool plain = !name.empty() && name.front() != '.' && std::all_of(name.begin(), name.end(), [](unsigned char letter) { return std::isalnum(letter) || letter == '.' || letter == '-' || letter == '_'; });
            if (!plain) throw std::runtime_error("The server sent a wrong file name");
            return name;
        }

        bool Same(const std::filesystem::path& file, const Net::Expected& expected) {
            std::error_code missing;
            if (std::filesystem::file_size(file, missing) != expected.size || missing) return false;
            std::ifstream stream(file, std::ios::binary);
            std::array<char, 65536> part{};
            Sha256 sum;
            while (stream.read(part.data(), part.size()), stream.gcount() > 0) sum.Add(part.data(), static_cast<std::size_t>(stream.gcount()));
            return sum.Finish() == expected.sha256;
        }

        void KeepOnly(const std::filesystem::path& folder, const std::vector<std::string>& names) {
            std::error_code ignored;
            std::vector<std::filesystem::path> old;
            for (std::filesystem::directory_iterator entry(folder, ignored), end; !ignored && entry != end; entry.increment(ignored)) {
                if (std::find(names.begin(), names.end(), entry->path().filename().string()) == names.end()) old.push_back(entry->path());
            }
            for (const auto& file : old) std::filesystem::remove(file, ignored);
        }
    }

    struct Fetch::Body {
        std::atomic<bool> stopped{false};
        std::atomic<bool> downloading{false};
        std::mutex lock;
        std::optional<Files> files;
        std::string problem;
    };

    void Fetch::Run(const std::shared_ptr<Body>& body, const std::string& show) {
        const nlohmann::json info = nlohmann::json::parse(Online::EventText(show, "quest.json"));
        if (info.at("format").get<int>() != kFormat) throw std::runtime_error("Update the menu to see this event");
        const std::filesystem::path folder = Config::Folder() / "Events" / show;
        const auto get = [&](const nlohmann::json& from) {
            const std::string name = FileName(from, "file");
            const Net::Expected expected{from.at("size").get<std::size_t>(), from.at("sha256").get<std::string>()};
            if (expected.size > kLargest) throw std::runtime_error("The event is too big");
            if (Same(folder / name, expected)) return folder / name;
            body->downloading = true;
            const std::filesystem::path part = folder / (name + ".part");
            Online::EventFile(show, name, part, expected, [&body](std::size_t) { return !body->stopped.load(); });
            std::filesystem::rename(part, folder / name);
            return folder / name;
        };
        const bool song = info.contains("song");
        std::vector<std::string> names{FileName(info, "file")};
        if (song) names.push_back(FileName(info["song"], "file"));
        std::filesystem::create_directories(folder);
        KeepOnly(folder, names);
        Files files;
        files.scenery = get(info);
        if (song) {
            try {
                files.song = get(info["song"]);
            } catch (const std::exception& error) {
                __android_log_print(ANDROID_LOG_WARN, "SillyAC", "event song: %s", error.what());
            }
        }
        if (info.contains("words")) files.words = Online::EventText(show, FileName(info, "words"));
        std::scoped_lock guard(body->lock);
        body->files = std::move(files);
    }

    Fetch::Fetch(const std::string& show) : body(std::make_shared<Body>()) {
        std::thread([body = body, show] {
            constexpr int kTries = 3;
            std::string problem = "The scenery could not be loaded";
            for (int i = 0; i < kTries && !body->stopped.load(); ++i) {
                if (i > 0) std::this_thread::sleep_for(std::chrono::seconds(2));
                try {
                    return Run(body, show);
                } catch (const nlohmann::json::exception&) {
                    problem = "The server sent a damaged answer";
                } catch (const std::exception& error) {
                    problem = error.what();
                } catch (...) {
                }
            }
            std::scoped_lock guard(body->lock);
            body->problem = problem;
        }).detach();
    }

    Fetch::~Fetch() { body->stopped = true; }

    bool Fetch::Downloading() const { return body->downloading.load(); }

    bool Fetch::Done(Files& files) const {
        std::scoped_lock guard(body->lock);
        if (!body->problem.empty()) throw std::runtime_error(body->problem);
        if (body->files) files = *body->files;
        return body->files.has_value();
    }
}
