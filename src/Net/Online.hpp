#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <vector>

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
        std::string room;
        std::uint32_t by = 0;
        bool mine = false;
        bool everywhere = false;
        bool placed = true;
        double start = 0.0;
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;
        float yaw = 0.0f;
        bool guard = false;
    };

    struct OpenRoom {
        std::string code;
        int mode = -1;
        std::string version;
        std::string region;
        int players = 0;
        int most = 0;

        bool operator==(const OpenRoom&) const = default;
    };

    struct Car {
        std::vector<int> look;
        std::vector<std::uint32_t> items;

        bool operator==(const Car&) const = default;
    };

    struct SeenCar : Car {
        std::vector<int> live;
        double heard = 0.0;
    };

    using Told = std::function<void(bool worked, const std::string& problem)>;
    using Saved = std::function<void(bool worked, const std::string& codeOrProblem)>;
    using Found = std::function<void(bool worked, const std::string& nameOrProblem, const std::string& data)>;
    using Met = std::function<void(bool worked, const std::string& problem, const OpenRoom& room)>;
    using Heard = std::function<void(const std::string& by, const std::string& payload)>;

    void Tick(const std::string& room, std::uint32_t id);
    bool Connected();
    int Count();
    int Role();
    std::string Status();
    std::string Mine();
    std::string Newest();
    bool Outdated();
    bool Locked();
    std::map<std::uint32_t, int> Room();
    void SaveBuild(const std::string& name, const std::string& data, Saved done);
    void FindBuild(const std::string& code, Found done);
    void DeleteBuild(const std::string& code);
    std::optional<Show> CurrentShow();
    void PlayShow(const Show& show, Told done);
    void PlaceShow(const Show& show);
    void StopShow(Told done);
    void ProtectShow(bool on, Told done);
    void StandIn(const std::string& room);
    bool Protected();
    void Tell(const std::string& message);
    void Question(const std::string& message, Told done);
    void SetHurry(bool on);
    std::uint32_t Me();
    std::string MyRoom();
    void SetMusic(bool on);
    std::set<std::uint32_t> Music();
    void SetCar(const std::optional<Car>& car);
    void CarLive(const std::vector<int>& live);
    std::map<std::uint32_t, SeenCar> Cars();
    std::string EventText(const std::string& show, const std::string& file);
    void EventFile(const std::string& show, const std::string& file, const std::filesystem::path& target, const Net::Expected& expected, const std::function<bool(std::size_t)>& progress);
    void SetJoinable(const std::optional<OpenRoom>& room);
    void JoinRandom(const std::string& version, const std::string& region, Met done);
    void OwnerPoke(std::uint32_t net, const std::string& room, const std::string& payload, Told done);
    void OwnerGrant(std::uint32_t net, const std::string& room, int role, Told done);
    void SetHeard(Heard listener);
    void SendMessage(const std::string& text, const std::string& to, std::uint32_t user, Told done);
    void StopMessage(Told done);
    void SetMessage(std::function<void(const std::string&)> listener);
}
