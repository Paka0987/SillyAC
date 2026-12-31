#include "Online.hpp"
#include "Core.hpp"
#include "Link.hpp"

#include <json.hpp>

#include <android/log.h>

#include <algorithm>
#include <chrono>
#include <condition_variable>
#include <deque>
#include <fstream>
#include <mutex>
#include <random>
#include <stdexcept>
#include <thread>

namespace Silly::Online {
    using nlohmann::json;

    namespace {
        constexpr Net::Address kServer{"astro-online.astro-online.workers.dev", 443, true};
        constexpr const char* kVersion = "2.0.0";
        constexpr double kFirstWait = 5.0;
        constexpr double kLongestWait = 300.0;
        constexpr double kRefusedWait = 900.0;
        constexpr double kPingGap = 25.0;
        constexpr double kSilence = 70.0;
        constexpr std::size_t kOwnerKey = 156;
        constexpr int kEvents = 2;

        using Answer = std::function<void(const json&)>;

        struct Refused : std::runtime_error {
            using std::runtime_error::runtime_error;
        };

        struct Place {
            std::string room;
            std::uint32_t id = 0;

            bool operator==(const Place&) const = default;
        };

        std::mutex lock;
        std::condition_variable changed;
        std::string status = "Off";
        bool connected = false;
        int count = 0;
        int role = 0;
        int newest = 0;
        Place wanted;
        std::map<std::uint32_t, int> members;
        std::set<std::uint32_t> players;
        bool music = false;
        std::optional<Show> live;
        std::deque<std::string> outbox;
        std::map<int, Answer> waiting;
        int nextQuestion = 0;
        Heard heard;
        std::function<void(const std::string&)> listener;
        bool wantJoinOn = false;
        std::string wantJoinCode;
        bool joinOnSent = false;
        std::string joinCodeSent;

        std::string Text(const json& from, const char* key) {
            return from.is_object() && from.contains(key) && from[key].is_string() ? from[key].get<std::string>() : "";
        }

        std::int64_t Number(const json& from, const char* key) {
            return from.is_object() && from.contains(key) && from[key].is_number_integer() ? from[key].get<std::int64_t>() : 0;
        }

        float Real(const json& from, const char* key) { return from.is_object() && from.contains(key) && from[key].is_number() ? from[key].get<float>() : 0.0f; }

        bool Yes(const json& from, const char* key, bool other) { return from.is_object() && from.contains(key) && from[key].is_boolean() ? from[key].get<bool>() : other; }

        json Part(const json& from, const char* key) { return from.is_object() && from.contains(key) ? from[key] : json(); }

        bool Worked(const json& answer) { return answer.is_object() && answer.contains("ok") && answer["ok"] == true; }

        std::string Problem(const json& answer) {
            const std::string text = Text(answer, "error");
            return text.empty() ? "The server had a problem" : text;
        }

        std::filesystem::path AccountFile() { return Config::Folder() / "account.json"; }
        std::filesystem::path OwnerFile() { return Config::Folder() / "owner.txt"; }

        void SetStatus(const std::string& text) {
            std::scoped_lock guard(lock);
            status = text;
        }

        void Note(const std::string& problem) {
            __android_log_print(ANDROID_LOG_WARN, "SillyAC", "online: %s", problem.c_str());
            std::ofstream(Config::Folder() / "online.txt", std::ios::trunc) << problem << "\n";
        }

        json Call(const std::string& path, const json& body) {
            const json answer = json::parse(Net::Post(kServer, path, body.dump()), nullptr, false);
            if (answer.is_discarded() || Text(answer, "error") == "not found") throw std::runtime_error("The server is not ready");
            return answer;
        }

        json LoadAccount() {
            std::ifstream stream(AccountFile());
            const json account = stream ? json::parse(stream, nullptr, false) : json();
            return Text(account, "id").empty() || Text(account, "key").empty() ? json() : account;
        }

        json Register() {
            const json answer = Call("/ac/api/register", json::object());
            if (!Worked(answer)) throw Refused(Problem(answer));
            const json account = {{"id", Text(Part(answer, "data"), "id")}, {"key", Text(Part(answer, "data"), "key")}};
            std::error_code ignored;
            std::filesystem::create_directories(Config::Folder(), ignored);
            std::ofstream(AccountFile(), std::ios::trunc) << account.dump(2);
            return account;
        }

        std::string Ticket() {
            json account = LoadAccount();
            const bool known = !account.is_null();
            if (!known) account = Register();
            json answer = Call("/ac/api/session", account);
            if (known && Text(answer, "error") == "bad account") answer = Call("/ac/api/session", Register());
            if (Text(answer, "error") == "banned") throw Refused("Banned: " + Text(answer, "reason"));
            if (!Worked(answer)) throw Refused(Problem(answer));
            return Text(Part(answer, "data"), "ticket");
        }

        std::string OwnerKey() {
            std::ifstream stream(OwnerFile());
            std::string key;
            stream >> key;
            const bool digits = std::all_of(key.begin(), key.end(), [](char letter) { return letter >= '0' && letter <= '9'; });
            return key.size() == kOwnerKey && digits ? key : "";
        }

        void Welcome(const json& message, bool claimed) {
            static bool greeted = false;
            const int online = static_cast<int>(Number(message, "online"));
            const int mine = static_cast<int>(Number(Part(message, "me"), "role"));
            {
                std::scoped_lock guard(lock);
                connected = true;
                status = "Online";
                count = online;
                role = mine;
            }
            if (claimed) {
                std::error_code ignored;
                std::filesystem::remove(OwnerFile(), ignored);
                Runtime::Notify("Owner", mine == kOwner ? "You are now the owner of Silly.AC" : "The server did not accept the key in owner.txt, it was removed");
            }
            __android_log_print(ANDROID_LOG_INFO, "SillyAC", "online: connected, role %d, %d online", mine, online);
            if (greeted) return;
            greeted = true;
            Runtime::Notify("Online", std::to_string(online) + (online == 1 ? " menu user online" : " menu users online") + (mine == kOwner ? ", you are the owner" : ""));
        }

        void ShowRoom(const json& message) {
            std::map<std::uint32_t, int> next;
            std::set<std::uint32_t> able;
            for (const json& user : Part(message, "users")) {
                const auto id = static_cast<std::uint32_t>(Number(user, "id"));
                next[id] = std::max(next[id], static_cast<int>(Number(user, "role")));
                if (Yes(user, "music", false)) able.insert(id);
            }
            std::scoped_lock guard(lock);
            if (Text(message, "room") != wanted.room) return;
            members = std::move(next);
            players = std::move(able);
        }

        void TakeShow(const json& message) {
            std::optional<Show> next;
            if (const std::string name = Text(message, "show"); !name.empty()) {
                next = Show{name, static_cast<int>(Number(message, "id")), Text(message, "room"), static_cast<std::uint32_t>(Number(message, "by")), false, Yes(message, "everywhere", false), Yes(message, "placed", true),
                            Runtime::Now() - static_cast<double>(Number(message, "at")) / 1000.0, Real(message, "x"), Real(message, "y"), Real(message, "z"), Real(message, "yaw")};
            }
            std::scoped_lock guard(lock);
            if (Text(message, "room") != wanted.room) return;
            if (next) next->mine = Yes(message, "mine", next->by == wanted.id);
            if (live && next && live->id == next->id) next->start = std::min(next->start, live->start);
            live = next;
        }

        void Finish(const json& message) {
            Answer answer;
            {
                std::scoped_lock guard(lock);
                const auto found = waiting.find(static_cast<int>(Number(message, "seq")));
                if (found == waiting.end()) return;
                answer = std::move(found->second);
                waiting.erase(found);
            }
            Runtime::Post([answer = std::move(answer), message] { answer(message); });
        }

        void ShowNewest(int build) {
            {
                std::scoped_lock guard(lock);
                if (build <= newest) return;
                newest = build;
            }
            if (Outdated()) Runtime::Notify("Update Available", "Build " + std::to_string(build) + " is out, you have " + std::to_string(Build()) + ". Open the launcher and press Update");
        }

        void TakeMessage(std::string text) {
            std::scoped_lock guard(lock);
            if (listener) Runtime::Post([listener = listener, text = std::move(text)] { listener(text); });
        }

        void Handle(const std::string& text, bool claimed) {
            const json message = json::parse(text, nullptr, false);
            const std::string kind = Text(message, "t");
            if (kind == "welcome") Welcome(message, claimed);
            else if (kind == "room") ShowRoom(message);
            else if (kind == "show") TakeShow(message);
            else if (kind == "result") Finish(message);
            else if (kind == "message") TakeMessage(Text(message, "text"));
            else if (kind == "build") ShowNewest(static_cast<int>(Number(message, "n")));
            else if (kind == "banned") throw Refused("Banned: " + Text(message, "reason"));
            else if (kind == "role") {
                std::scoped_lock guard(lock);
                role = static_cast<int>(Number(message, "role"));
            } else if (kind == "online") {
                std::scoped_lock guard(lock);
                count = static_cast<int>(Number(message, "n"));
            } else if (kind == "owner_poke") {
                Heard cb;
                {
                    std::scoped_lock guard(lock);
                    cb = heard;
                }
                if (cb) {
                    std::string by = Text(message, "by");
                    std::string payload = Text(message, "payload");
                    Runtime::Post([cb, by = std::move(by), payload = std::move(payload)] { cb(by, payload); });
                }
            }
        }

        void Lose(const std::string& reason) {
            std::map<int, Answer> lost;
            {
                std::scoped_lock guard(lock);
                connected = false;
                status = reason;
                count = 0;
                members.clear();
                players.clear();
                outbox.clear();
                joinOnSent = false;
                joinCodeSent.clear();
                lost.swap(waiting);
            }
            for (auto& [id, answer] : lost) Runtime::Post([answer = std::move(answer)] { answer(json::object({{"error", "The connection was lost"}})); });
        }

        void Talk(double& wait) {
            SetStatus("Connecting");
            Net::Link link(kServer, "/ac/api/ws?t=" + Ticket());
            const std::string key = OwnerKey();
            json hello = {{"t", "hello"}, {"ver", kVersion}, {"watch", true}, {"events", kEvents}};
            if (!key.empty()) hello["owner"] = key;
            link.Send(hello.dump());
            bool claimed = !key.empty();
            Place told;
            bool toldMusic = false;
            double nextPing = Runtime::Now() + kPingGap;
            while (Options::menuOnline.On()) {
                for (const std::string& text : link.Receive()) {
                    Handle(text, claimed);
                    if (!Connected()) continue;
                    claimed = false;
                    wait = kFirstWait;
                }
                const double now = Runtime::Now();
                if (now - link.LastHeard() > kSilence) throw std::runtime_error("The connection went quiet");
                if (now >= nextPing) {
                    nextPing = now + kPingGap;
                    link.Ping();
                }
                if (!Connected()) continue;
                std::deque<std::string> messages;
                {
                    std::scoped_lock guard(lock);
                    messages.swap(outbox);
                    const bool moved = !(wanted == told);
                    if (moved) {
                        told = wanted;
                        members.clear();
                        messages.push_front(json({{"t", "room"}, {"room", told.room}, {"id", told.id}}).dump());
                        __android_log_print(ANDROID_LOG_INFO, "SillyAC", "online: %s", told.room.empty() ? "not in a room" : "told the server which room this is");
                    }
                    if (music != toldMusic || (moved && toldMusic)) {
                        toldMusic = music;
                        messages.push_back(json({{"t", "show_music"}, {"on", music}}).dump());
                    }
                    if (wantJoinOn != joinOnSent || wantJoinCode != joinCodeSent) {
                        joinOnSent = wantJoinOn;
                        joinCodeSent = wantJoinCode;
                        messages.push_back(json({{"t", "join_set"}, {"on", wantJoinOn}, {"code", wantJoinCode}}).dump());
                    }
                }
                for (const std::string& message : messages) link.Send(message);
            }
        }

        void Rest(double seconds) {
            std::unique_lock guard(lock);
            changed.wait_for(guard, std::chrono::duration<double>(seconds), [] { return !Options::menuOnline.On(); });
        }

        void Run() {
            std::mt19937 random{std::random_device{}()};
            double wait = kFirstWait;
            while (true) {
                if (!Options::menuOnline.On()) {
                    std::unique_lock guard(lock);
                    changed.wait(guard, [] { return Options::menuOnline.On(); });
                }
                try {
                    Talk(wait);
                    Lose("Off");
                    continue;
                } catch (const Refused& problem) {
                    wait = kRefusedWait;
                    Lose(problem.what());
                    Note(problem.what());
                } catch (const std::exception& problem) {
                    Lose("Can't reach the server");
                    Note(problem.what());
                }
                Rest(wait * std::uniform_real_distribution(0.75, 1.25)(random));
                wait = std::min(wait * 2.0, kLongestWait);
            }
        }

        void Ask(json question, Answer answer) {
            {
                std::scoped_lock guard(lock);
                if (connected) {
                    question["seq"] = ++nextQuestion;
                    waiting.emplace(nextQuestion, std::move(answer));
                    outbox.push_back(question.dump(-1, ' ', false, json::error_handler_t::replace));
                    return;
                }
            }
            answer(json::object({{"error", "You are not online"}}));
        }
    }

    void Tick(const std::string& room, std::uint32_t id) {
        static bool started = false;
        static bool on = false;
        if (!started && Options::menuOnline.On()) {
            started = true;
            std::thread(Run).detach();
        }
        std::scoped_lock guard(lock);
        const Place next = id == 0 || room.empty() ? Place{} : Place{room, id};
        if (next.room != wanted.room) {
            live.reset();
            players.clear();
        }
        wanted = next;
        if (on != Options::menuOnline.On()) changed.notify_all();
        on = Options::menuOnline.On();
    }

    bool Connected() {
        std::scoped_lock guard(lock);
        return connected;
    }

    int Count() {
        std::scoped_lock guard(lock);
        return connected ? count : 0;
    }

    int Role() {
        std::scoped_lock guard(lock);
        return connected ? role : 0;
    }

    std::string Status() {
        std::scoped_lock guard(lock);
        return status;
    }

    int Build() { return SILLY_BUILD; }

    int NewestBuild() {
        std::scoped_lock guard(lock);
        return newest;
    }

    bool Outdated() { return Build() > 0 && NewestBuild() > Build(); }

    std::map<std::uint32_t, int> Room() {
        std::scoped_lock guard(lock);
        return members;
    }

    void SaveBuild(const std::string& name, const std::string& data, Saved done) {
        Ask({{"t", "build_save"}, {"name", name}, {"data", data}}, [done = std::move(done)](const json& answer) {
            if (Worked(answer)) done(true, Text(Part(answer, "data"), "code"));
            else done(false, Problem(answer));
        });
    }

    void FindBuild(const std::string& code, Found done) {
        Ask({{"t", "build_get"}, {"code", code}}, [done = std::move(done)](const json& answer) {
            const json data = Part(answer, "data");
            if (Worked(answer)) done(true, Text(data, "name"), Text(data, "data"));
            else done(false, Problem(answer), "");
        });
    }

    void DeleteBuild(const std::string& code) {
        Ask({{"t", "build_delete"}, {"code", code}}, [](const json&) {});
    }

    std::optional<Show> CurrentShow() {
        std::scoped_lock guard(lock);
        return live;
    }

    void PlayShow(const Show& show, Told done) {
        Ask({{"t", "show_play"}, {"show", show.name}, {"everywhere", show.everywhere}, {"x", show.x}, {"y", show.y}, {"z", show.z}, {"yaw", show.yaw}},
            [done = std::move(done)](const json& answer) { done(Worked(answer), Worked(answer) ? "" : Problem(answer)); });
    }

    void PlaceShow(const Show& show) {
        const json spot = {{"t", "show_here"}, {"id", show.id}, {"x", show.x}, {"y", show.y}, {"z", show.z}, {"yaw", show.yaw}};
        std::scoped_lock guard(lock);
        if (connected) outbox.push_back(spot.dump());
    }

    std::uint32_t Me() {
        std::scoped_lock guard(lock);
        return wanted.id;
    }

    std::string MyRoom() {
        std::scoped_lock guard(lock);
        return wanted.room;
    }

    void SetMusic(bool on) {
        std::scoped_lock guard(lock);
        music = on;
    }

    std::set<std::uint32_t> Music() {
        std::scoped_lock guard(lock);
        return players;
    }

    void StopShow(Told done) {
        Ask({{"t", "show_stop"}}, [done = std::move(done)](const json& answer) { done(Worked(answer), Worked(answer) ? "" : Problem(answer)); });
    }

    std::string EventText(const std::string& show, const std::string& file) { return Net::Get(kServer, "/ac/api/event/" + show + "/" + file); }

    void EventFile(const std::string& show, const std::string& file, const std::filesystem::path& target, const Net::Expected& expected, const std::function<bool(std::size_t)>& progress) {
        Net::Download(kServer, "/ac/api/event/" + show + "/" + file, target, expected, progress);
    }

    void SetJoinable(bool on, const std::string& code) {
        std::scoped_lock guard(lock);
        wantJoinOn = on;
        wantJoinCode = code;
        changed.notify_all();
    }

    void JoinRandom(Found done) {
        Ask({{"t", "join_random"}}, [done = std::move(done)](const json& answer) {
            const json data = Part(answer, "data");
            if (Worked(answer)) done(true, Text(data, "name"), Text(data, "code"));
            else done(false, Problem(answer), "");
        });
    }

    void OwnerPoke(std::uint32_t net, const std::string& room, const std::string& payload, Told done) {
        Ask({{"t", "owner_poke"}, {"net", net}, {"room", room}, {"payload", payload}}, [done = std::move(done)](const json& answer) {
            done(Worked(answer), Worked(answer) ? "" : Problem(answer));
        });
    }

    void OwnerGrant(std::uint32_t net, const std::string& room, int role, Told done) {
        Ask({{"t", "owner_grant"}, {"net", net}, {"room", room}, {"role", role}}, [done = std::move(done)](const json& answer) {
            done(Worked(answer), Worked(answer) ? Text(Part(answer, "data"), "roleName") : Problem(answer));
        });
    }

    void SendMessage(const std::string& text, const std::string& to, std::uint32_t user, Told done) {
        Ask({{"t", "message_send"}, {"text", text}, {"to", to}, {"net", user}}, [done = std::move(done)](const json& answer) {
            done(Worked(answer), Worked(answer) ? std::to_string(Number(Part(answer, "data"), "menus")) : Problem(answer));
        });
    }

    void StopMessage(Told done) {
        Ask({{"t", "message_stop"}}, [done = std::move(done)](const json& answer) { done(Worked(answer), Worked(answer) ? "" : Problem(answer)); });
    }

    void SetMessage(std::function<void(const std::string&)> wanted) {
        std::scoped_lock guard(lock);
        listener = std::move(wanted);
    }

    void SetHeard(Heard listener) {
        std::scoped_lock guard(lock);
        heard = std::move(listener);
    }
}
