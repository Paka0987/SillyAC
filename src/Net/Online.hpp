#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <map>
#include <optional>
#include <string>

namespace Silly::Net {
    struct Expected;
}

namespace Silly::Online {
    inline constexpr int kAdmin = 3;
    inline constexpr int kOwner = 4;
    inline constexpr int kVIP = 5;
    inline constexpr int kCoolPerson = 6;

    struct Show {
        std::string name;
        int id = 0;
        std::uint32_t by = 0;
        bool mine = false;
        double start = 0.0;
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;
        float yaw = 0.0f;
    };

    using Told = std::function<void(bool worked, const std::string& problem)>;
    using Saved = std::function<void(bool worked, const std::string& codeOrProblem)>;
    using Found = std::function<void(bool worked, const std::string& nameOrProblem, const std::string& data)>;
    using Heard = std::function<void(const std::string& by, const std::string& payload)>;

    void Tick(const std::string& room, std::uint32_t id);
    bool Connected();
    int Count();
    int Role();
    std::string Status();
    int Build();
    int NewestBuild();
    bool Outdated();
    std::map<std::uint32_t, int> Room();
    void SaveBuild(const std::string& name, const std::string& data, Saved done);
    void FindBuild(const std::string& code, Found done);
    void DeleteBuild(const std::string& code);
    std::optional<Show> CurrentShow();
    void PlayShow(const std::string& name, float x, float y, float z, float yaw, Told done);
    void StopShow(Told done);
    std::string EventText(const std::string& show, const std::string& file);
    void EventFile(const std::string& show, const std::string& file, const std::filesystem::path& target, const Net::Expected& expected, const std::function<bool(std::size_t)>& progress);
    void SetJoinable(bool on, const std::string& code);
    void JoinRandom(Found done);
    void OwnerPoke(std::uint32_t net, const std::string& room, const std::string& payload, Told done);
    void OwnerGrant(std::uint32_t net, const std::string& room, int role, Told done);
    void SetHeard(Heard listener);
}
