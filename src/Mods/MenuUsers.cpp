#include "MenuUsers.hpp"
#include "Categories.hpp"
#include "Core.hpp"
#include "Labels.hpp"
#include "LinePool.hpp"
#include "Motion.hpp"
#include "Online.hpp"

#include <android/log.h>

#include <algorithm>
#include <cstdio>
#include <list>
#include <set>
#include <string>

namespace Silly::MenuUsers {
    using namespace Game;

    namespace {
        constexpr std::uintptr_t kCrownLabel = 2;
        constexpr std::uintptr_t kMyCrownLabel = 3;
        constexpr float kGold[] = {1.0f, 0.8f, 0.15f};
        constexpr float kAdminColor[] = {1.0f, 0.35f, 0.35f};
        constexpr float kHostColor[] = {0.35f, 0.8f, 1.0f};
        constexpr float kTesterColor[] = {0.4f, 0.95f, 0.5f};
        constexpr float kVIPColor[] = {0.95f, 0.75f, 0.1f};
        constexpr float kCoolColor[] = {1.0f, 0.55f, 0.9f};

        const char* RoleText(int role) {
            if (role == Online::kAdmin) return "Admin";
            if (role == 2) return "Event Host";
            if (role == 1) return "Beta Tester";
            if (role == Online::kVIP) return "VIP";
            if (role == Online::kCoolPerson) return "Cool Person";
            return nullptr;
        }

        std::array<float, 3> RoleColor(int role) {
            if (role == Online::kAdmin) return {kAdminColor[0], kAdminColor[1], kAdminColor[2]};
            if (role == 2) return {kHostColor[0], kHostColor[1], kHostColor[2]};
            if (role == 1) return {kTesterColor[0], kTesterColor[1], kTesterColor[2]};
            if (role == Online::kVIP) return {kVIPColor[0], kVIPColor[1], kVIPColor[2]};
            if (role == Online::kCoolPerson) return {kCoolColor[0], kCoolColor[1], kCoolColor[2]};
            return {1.0f, 1.0f, 1.0f};
        }

        struct User {
            Ref<NetPlayer> player;
            int role = 0;
        };

        std::list<User> users;
        std::set<std::uint32_t> announced;
        LinePool markers;
        std::size_t lastSeen = 0;
        std::size_t lastHere = 0;

        BNM::Class RunnerType() {
            static BNM::Class type("Fusion", "NetworkRunner");
            return type;
        }

        std::string RoomKeyLocal() {
            static BNM::Method<Il2CppObject*> session = RunnerType().GetMethod("get_SessionInfo", 0);
            static BNM::Method<BNM::Structures::Mono::String*> name = BNM::Class("Fusion", "SessionInfo").GetMethod("get_Name", 0);
            Il2CppObject* current = NetPlayer::Runner();
            if (!current) return "";
            Il2CppObject* info = session[current]();
            BNM::Structures::Mono::String* text = info ? name[info]() : nullptr;
            const std::string room = text ? text->str() : "";
            if (room.empty()) return "";
            std::uint64_t hash = 0xcbf29ce484222325ULL;
            for (const char letter : room) hash = (hash ^ static_cast<unsigned char>(letter)) * 0x100000001b3ULL;
            char key[13];
            std::snprintf(key, sizeof key, "%012llX", static_cast<unsigned long long>(hash & 0xFFFFFFFFFFFFULL));
            return key;
        }

        std::uint32_t Id(NetPlayer* other) {
            static BNM::Method<std::uint32_t> method = NetPlayer::Type().GetMethod("get_objectID", 0);
            return method[other]();
        }

        std::uint32_t MyId() {
            static BNM::Method<std::uint32_t> method = NetPlayer::Type().GetMethod("get_localObjectID", 0);
            return method();
        }

        void Greet(std::uint32_t id, const std::string& name, int role) {
            if (!announced.insert(id).second) return;
            if (role == Online::kOwner) Runtime::Notify("Owner", name + " made Silly.AC and is here");
            else if (const char* tag = RoleText(role)) Runtime::Notify(tag, name + " is here");
            else Runtime::Notify("Menu User", name + " is using Silly.AC");
        }

        void Exchange(const std::vector<NetPlayer*>& others) {
            const std::uint32_t mine = MyId();
            Online::Tick(mine != 0 && Options::showMenuUser.On() ? RoomKeyLocal() : "", mine);
            const auto roles = Online::Room();
            users.clear();
            std::set<std::uint32_t> present;
            for (NetPlayer* other : others) {
                const std::uint32_t id = Id(other);
                const auto found = roles.find(id);
                if (id == 0 || id == mine || found == roles.end()) continue;
                present.insert(id);
                User& user = users.emplace_back();
                user.player.Set(other);
                user.role = found->second;
                Greet(id, other->DisplayName(), user.role);
            }
            if (roles.size() != lastHere || users.size() != lastSeen) {
                lastHere = roles.size();
                lastSeen = users.size();
                __android_log_print(ANDROID_LOG_INFO, "SillyAC", "menu users: the server lists %d in this room, %d found among %d players", static_cast<int>(lastHere), static_cast<int>(lastSeen), static_cast<int>(others.size()));
            }
            std::erase_if(announced, [&](std::uint32_t id) { return !present.contains(id); });
        }

        ::Transform* HeadOf(const User& user) {
            NetPlayer* other = user.player.Get();
            ::Transform* head = other ? other->Part("head") : nullptr;
            return head && head->Alive() ? head : nullptr;
        }

        void DrawOwner(std::uintptr_t label, Vector3 middle, float size) {
            Labels::DrawCrown(middle, size, {kGold[0], kGold[1], kGold[2]});
            Labels::Draw(label, "Owner", middle + kUp * (size * 0.8f), size * 0.5f, {kGold[0], kGold[1], kGold[2]});
        }

        void DrawTheirs(Vector3 head) {
            const float size = std::max(Vector3::Distance(player->Head()->GetPosition(), head) * 0.045f, 0.24f);
            DrawOwner(kCrownLabel, head + kUp * (0.42f + size * 0.5f), size);
        }

        void DrawMine() {
            constexpr float kAhead = 0.75f;
            constexpr float kAbove = 0.42f;
            constexpr float kSize = 0.1f;
            ::Transform* head = player->Head();
            const Vector3 ahead = Vector3::Cross(Flat(head->GetRight()), kUp);
            DrawOwner(kMyCrownLabel, head->GetPosition() + ahead * kAhead + kUp * kAbove, kSize);
        }

        void DrawMarkers() {
            markers.Begin();
            constexpr float kLift = 0.55f;
            constexpr float kWide = 0.08f;
            constexpr float kTall = 0.13f;
            for (const User& user : users) {
                ::Transform* head = user.role == Online::kOwner ? nullptr : HeadOf(user);
                if (!head) continue;
                const Vector3 centre = head->GetPosition() + Vector3(0.0f, kLift, 0.0f);
                const Vector3 top = centre + Vector3(0.0f, kTall, 0.0f);
                const Vector3 bottom = centre - Vector3(0.0f, kTall, 0.0f);
                const Vector3 sides[] = {centre + Vector3(kWide, 0.0f, 0.0f), centre + Vector3(0.0f, 0.0f, kWide),
                                         centre - Vector3(kWide, 0.0f, 0.0f), centre - Vector3(0.0f, 0.0f, kWide)};
                markers.Draw({top, sides[0], bottom, sides[2], top, sides[1], bottom, sides[3], top}, ThemeColour());
                markers.Draw({sides[0], sides[1], sides[2], sides[3], sides[0]}, ThemeColour());
            }
            markers.End();
        }

        bool Supported() {
            return HasMethod("NetPlayer", "get_objectID", 0) && HasMethod("NetPlayer", "get_localObjectID", 0) && BNM::Class("Fusion", "SimulationBehaviour").GetMethod("get_Runner", 0).IsValid()
                    && RunnerType().GetMethod("get_SessionInfo", 0).IsValid() && BNM::Class("Fusion", "SessionInfo").GetMethod("get_Name", 0).IsValid();
        }
    }

    void Update(const std::vector<NetPlayer*>& others) {
        constexpr int kMostErrors = 5;
        static const bool supported = Supported();
        static int errors = 0;
        if (!supported || errors >= kMostErrors) return Online::Tick("", 0);
        try {
            Exchange(others);
            errors = 0;
        } catch (...) {
            ++errors;
            users.clear();
            if (errors == kMostErrors) Runtime::Notify("Menu Users", "Stopped after an error");
        }
    }

    namespace {
        std::string nametagOriginal;
        std::string nametagApplied;
        bool nametagKnownOriginal = false;
        double nextNametag = 0.0;

        void (*oldLeaderboardUpdateUI)(void*, int, BNM::Structures::Mono::String*, int) = nullptr;

        void LeaderboardUpdateUIHook(void* self, int ranking, BNM::Structures::Mono::String* name, int score) {
            const std::string wanted = Config::Note("nametag");
            if (!wanted.empty() && name && nametagKnownOriginal) {
                try {
                    const std::string current = name->str();
                    if (current == nametagOriginal) {
                        oldLeaderboardUpdateUI(self, ranking, BNM::CreateMonoString(wanted), score);
                        return;
                    }
                } catch (...) {}
            }
            oldLeaderboardUpdateUI(self, ranking, name, score);
        }

        void ArmLeaderboardHook() {
            static bool armed = false;
            if (armed) return;
            armed = true;
            BNM::Class leaderboard = Find("LeaderBoardItem");
            if (!leaderboard.IsValid()) return;
            auto method = leaderboard.GetMethod("UpdateUI", 3);
            if (method.IsValid()) BNM::BasicHook(method, &LeaderboardUpdateUIHook, oldLeaderboardUpdateUI);
        }

        void ApplyNametag() {
            const std::string wanted = Config::Note("nametag");
            const double now = Runtime::Now();
            if (wanted == nametagApplied && now < nextNametag) return;
            nextNametag = now + 2.0;
            static BNM::Method<BNM::Structures::Mono::String*> getName = NetPlayer::Type().GetMethod("get_displayName", 0);
            static BNM::Method<void> setName = NetPlayer::Type().GetMethod("set_displayName", 1);
            if (!getName.IsValid() || !setName.IsValid()) return;
            NetPlayer* local = NetPlayer::Local();
            if (!local) return;
            if (!nametagKnownOriginal) {
                auto* str = getName[local]();
                nametagOriginal = str ? str->str() : "";
                nametagKnownOriginal = true;
                ArmLeaderboardHook();
            }
            const std::string& target = wanted.empty() ? nametagOriginal : wanted;
            setName[local](BNM::CreateMonoString(target));
            nametagApplied = wanted;
        }
    }

    void Tick() {
        const auto owner = std::find_if(users.begin(), users.end(), [](const User& user) { return user.role == Online::kOwner; });
        ::Transform* ownerHead = owner != users.end() ? HeadOf(*owner) : nullptr;
        if (ownerHead) DrawTheirs(ownerHead->GetPosition());
        if (Online::Role() == Online::kOwner && Options::showMyCrown.On()) DrawMine();
        std::uintptr_t key = 0x10;
        for (const User& user : users) {
            const char* label = RoleText(user.role);
            if (!label) continue;
            ::Transform* head = HeadOf(user);
            if (!head) continue;
            const Vector3 position = head->GetPosition();
            const float size = std::max(Vector3::Distance(player->Head()->GetPosition(), position) * 0.045f, 0.22f);
            Labels::Draw(key++, label, position + kUp * (0.42f + size * 0.5f), size * 0.55f, RoleColor(user.role));
        }
        ApplyNametag();
    }

    std::vector<std::pair<std::uint32_t, std::string>> InRoom() {
        std::vector<std::pair<std::uint32_t, std::string>> list;
        for (const User& user : users) {
            NetPlayer* other = user.player.Get();
            if (!other) continue;
            list.emplace_back(Id(other), other->DisplayName());
        }
        return list;
    }

    std::map<std::uint32_t, Vector3> Heads() {
        std::map<std::uint32_t, Vector3> list;
        for (const User& user : users) {
            if (::Transform* head = HeadOf(user)) list[Id(user.player.Get())] = head->GetPosition();
        }
        return list;
    }

    std::string RoomKey() { return RoomKeyLocal(); }

    int Role(NetPlayer* other) {
        const auto found = std::find_if(users.begin(), users.end(), [other](const User& user) { return user.player.Get() == other; });
        return found == users.end() ? -1 : found->role;
    }

    void Register() {
        Registry::AddToggle(Category::kOnline, "Menu User Markers", "Draws a diamond over everyone who uses this menu, the owner always has a crown", DrawMarkers, {},
                            [] { markers.Clear(); }).supported = Supported;
    }
}
