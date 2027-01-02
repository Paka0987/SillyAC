#include "ModChecker.hpp"
#include "Arms.hpp"
#include "Categories.hpp"
#include "Core.hpp"
#include "Game.hpp"
#include "Labels.hpp"
#include "MenuUsers.hpp"
#include "Mods.hpp"
#include "Motion.hpp"
#include "Pace.hpp"
#include "PhotonCard.hpp"
#include "Room.hpp"

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <iterator>
#include <map>
#include <mutex>
#include <optional>
#include <set>
#include <utility>

namespace Silly::ModChecker {
    using namespace Game;

    namespace {
        constexpr const char* kTitle = "Mod Checker";
        constexpr const char* kOurs = "Silly.AC";
        constexpr double kGap = 1.0;
        constexpr std::size_t kMostSigns = 14;
        constexpr std::size_t kLongestSummary = 34;
        constexpr float kNear = 30.0f;

        struct Pose {
            Vector3 head;
            std::array<Vector3, 2> hands;
            double time = 0.0;
        };

        struct Counts {
            int size = 0;
            int safe = 0;
            int name = 0;
            int air = 0;
            int fast = 0;
            std::array<int, 2> reach{};
        };

        struct Watch {
            Person person;
            Ref<NetPlayer> body;
            std::optional<Pose> last;
            Counts counts;
            std::vector<std::string> fresh;
        };

        std::mutex lock;
        std::vector<Person> shown;
        std::atomic<std::uint32_t> opened{0};
        std::map<std::uint32_t, Watch> watches;
        std::string room;
        Pace pace;
        Mod* checker = nullptr;

        bool Steady(int& count, bool now, int needed) {
            count = now ? count + 1 : 0;
            return count >= needed;
        }

        void Add(Watch& watch, const std::string& mod, const std::string& proof, bool sure = true) {
            std::vector<Sign>& signs = watch.person.signs;
            if (signs.size() >= kMostSigns || std::any_of(signs.begin(), signs.end(), [&](const Sign& sign) { return sign.mod == mod; })) return;
            signs.push_back({mod, proof, sure});
            if (mod != kOurs) watch.fresh.push_back(signs.back().Label());
        }

        std::string Join(const std::vector<std::string>& names) {
            std::string text;
            std::size_t used = 0;
            for (const std::string& name : names) {
                if (used > 0 && text.size() + name.size() + 2 > kLongestSummary) break;
                text += (used == 0 ? "" : ", ") + name;
                ++used;
            }
            return used < names.size() ? text + " +" + std::to_string(names.size() - used) : text;
        }

        bool Flag(NetPlayer* person, BNM::Method<bool>& method) { return method.IsValid() && method[person](); }

        bool OwnBody(NetPlayer* person) {
            static BNM::Method<bool> own = NetPlayer::Type().GetMethod("get_isAliveAndControllingBody", 0);
            static BNM::Method<bool> monster = NetPlayer::Type().GetMethod("get_isMonsterForm", 0);
            static BNM::Method<::Component*> carrier = NetPlayer::Type().GetMethod("get_attachedTo", 0);
            if (!own.IsValid() || !monster.IsValid() || !carrier.IsValid() || !own[person]() || monster[person]()) return false;
            const ::Component* carried = carrier[person]();
            return !carried || !carried->Alive();
        }

        bool FreeHands(NetPlayer* person) {
            static BNM::Method<::Component*> hand = NetPlayer::Type().GetMethod("GetHandInteractor", 1);
            static BNM::Method<bool> holds = Find("HandInteractor").GetMethod("get_hasAnythingGrabbed", 0);
            if (!hand.IsValid() || !holds.IsValid()) return false;
            for (const int side : {0, 1}) {
                ::Component* grip = hand[person](side);
                if (!grip || !grip->Alive() || holds[grip]()) return false;
            }
            return true;
        }

        void CheckPhoton(Watch& watch, NetPlayer* person, const std::set<std::string>& normal) {
            constexpr int kNameChecks = 5;
            const auto read = [&](const std::optional<PhotonCard>& card, const char* place) {
                if (!card) return;
                for (const auto& [key, value] : card->properties) if (!normal.contains(key)) Add(watch, key, std::string("Custom property in the ") + place + " room, set to " + value);
            };
            const std::optional<PhotonCard> voice = PhotonCard::InVoice(person);
            read(PhotonCard::InRoom(person), "game");
            read(voice, "voice");
            const std::string& name = watch.person.name;
            const bool other = voice && !voice->nickname.empty() && !name.empty() && !voice->nickname.starts_with(name) && !name.starts_with(voice->nickname);
            if (Steady(watch.counts.name, other, kNameChecks)) Add(watch, "Name Changer", "The name over their head is not the name of their account", false);
        }

        void CheckState(Watch& watch, NetPlayer* person, bool own) {
            constexpr float kStep = 1.5f;
            constexpr float kSlack = 0.05f;
            constexpr int kSizeChecks = 3;
            constexpr int kSafeChecks = 12;
            static BNM::Method<bool> safe = NetPlayer::Type().GetMethod("get_isInvincible", 0);
            const float size = own ? person->Scale().value_or(1.0f) : 1.0f;
            const float steps = size > 0.0f ? std::log(size) / std::log(kStep) : 0.0f;
            if (Steady(watch.counts.size, std::fabs(steps - std::round(steps)) > kSlack, kSizeChecks)) Add(watch, "Size Changer", "Their size is one the game never gives anyone");
            if (Steady(watch.counts.safe, Flag(person, safe), kSafeChecks)) Add(watch, "God Mode", "They can't be hurt for much longer than the 4 seconds after a revive");
        }

        void CheckArms(Watch& watch, const Pose& now, const Pose& last, float size) {
            constexpr float kSlack = 1.15f;
            constexpr float kMoves = 0.02f;
            constexpr int kChecks = 3;
            const float longest = Arms::Natural() * size * kSlack;
            for (std::size_t i = 0; i < now.hands.size(); ++i) {
                const Vector3 hand = now.hands[i] - now.head;
                const bool moves = Vector3::Distance(hand, last.hands[i] - last.head) > kMoves;
                if (Steady(watch.counts.reach[i], longest > 0.0f && hand.magnitude() > longest && moves, kChecks)) Add(watch, "Long Arms", "Their hands reach further than the game allows");
            }
        }

        bool InAir(Vector3 head, float size) {
            constexpr float kBody = 0.6f;
            constexpr float kDrop = 3.5f;
            constexpr float kArm = 1.2f;
            const float arm = kArm * std::max(size, 1.0f);
            if (Blocked(head - kUp * (kBody * size), kUp * -1.0f, kDrop)) return false;
            const Vector3 ways[] = {kUp, {1.0f, 0.0f, 0.0f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f, -1.0f}};
            return std::none_of(std::begin(ways), std::end(ways), [&](const Vector3& way) { return Blocked(head, way, arm); });
        }

        void CheckMoves(Watch& watch, NetPlayer* person, const Pose& now, const Pose& last, float size) {
            constexpr float kFast = 20.0f;
            constexpr float kFalling = -2.0f;
            constexpr int kFastChecks = 4;
            constexpr int kAirChecks = 6;
            static BNM::Method<bool> wet = NetPlayer::Type().GetMethod("get_isWet", 0);
            const Vector3 way = (now.head - last.head) / static_cast<float>(std::max(now.time - last.time, 0.1));
            const bool free = FreeHands(person);
            const bool fast = Vector3(way.x, 0.0f, way.z).magnitude() > kFast * std::max(size, 1.0f);
            if (Steady(watch.counts.fast, free && fast, kFastChecks)) Add(watch, "Speed Boost", "They kept moving much faster than anyone can run", false);
            const bool floating = free && way.y > kFalling && !Flag(person, wet) && InAir(now.head, size);
            if (Steady(watch.counts.air, floating, kAirChecks)) Add(watch, "Fly", "They stayed up in the air with empty hands. Some game effects do that too", false);
        }

        void CheckBody(Watch& watch, NetPlayer* person, bool own) {
            ::Transform* parts[] = {person->Part("head"), person->Part("handLeft"), person->Part("handRight")};
            const bool whole = std::all_of(std::begin(parts), std::end(parts), [](::Transform* part) { return part && part->Alive(); });
            const bool near = whole && Vector3::Distance(player->Head()->GetPosition(), parts[0]->GetPosition()) < kNear;
            if (!own || !near) {
                watch.last.reset();
                watch.counts.air = watch.counts.fast = 0;
                watch.counts.reach = {};
                return;
            }
            const Pose now{parts[0]->GetPosition(), {parts[1]->GetPosition(), parts[2]->GetPosition()}, Runtime::Now()};
            const float size = std::max(person->Scale().value_or(1.0f), 0.01f);
            if (watch.last) {
                CheckArms(watch, now, *watch.last, size);
                CheckMoves(watch, person, now, *watch.last, size);
            }
            watch.last = now;
        }

        void CheckAll() {
            if (const std::string code = Room::Code(); code != room) {
                room = code;
                watches.clear();
            }
            const std::set<std::string> normal = PhotonCard::MyKeys();
            std::set<std::uint32_t> here;
            for (NetPlayer* person : Mods::OtherPlayers()) {
                const std::uint32_t id = MenuUsers::NumberOf(person);
                if (id == 0) continue;
                here.insert(id);
                Watch& watch = watches[id];
                if (watch.body.Get() != person) watch.body.Set(person);
                watch.person.id = id;
                watch.person.name = person->DisplayName();
                const bool own = OwnBody(person);
                if (MenuUsers::Role(person) >= 0) Add(watch, kOurs, "Their menu is connected to the same server as yours");
                CheckPhoton(watch, person, normal);
                CheckState(watch, person, own);
                CheckBody(watch, person, own);
                if (!watch.fresh.empty()) Runtime::Notify(kTitle, watch.person.name + ": " + Join(watch.fresh));
                watch.fresh.clear();
            }
            std::erase_if(watches, [&](const auto& entry) { return !here.contains(entry.first); });
            std::vector<Person> people;
            for (const auto& [id, watch] : watches) people.push_back(watch.person);
            std::stable_partition(people.begin(), people.end(), [](const Person& person) { return !person.signs.empty(); });
            std::scoped_lock guard(lock);
            shown = std::move(people);
        }

        void DrawNames() {
            constexpr float kLift = 0.72f;
            constexpr float kFar = 40.0f;
            constexpr std::array<float, 3> kSure = {1.0f, 0.45f, 0.35f};
            constexpr std::array<float, 3> kMaybe = {1.0f, 0.85f, 0.3f};
            for (const auto& [id, watch] : watches) {
                std::vector<std::string> mods;
                bool sure = false;
                for (const Sign& sign : watch.person.signs) {
                    if (sign.mod == kOurs) continue;
                    mods.push_back(sign.Label());
                    sure |= sign.sure;
                }
                NetPlayer* person = mods.empty() ? nullptr : watch.body.Get();
                ::Transform* head = person ? person->Part("head") : nullptr;
                if (!head || !head->Alive()) continue;
                const Vector3 spot = head->GetPosition();
                const float distance = Vector3::Distance(player->Head()->GetPosition(), spot);
                if (distance > kFar) continue;
                Labels::Draw(reinterpret_cast<std::uintptr_t>(person) + 1, Join(mods), spot + kUp * (kLift + distance * 0.04f), std::max(distance * 0.025f, 0.05f), sure ? kSure : kMaybe);
            }
        }

        void Update() {
            if (pace.Due(kGap)) CheckAll();
            DrawNames();
        }

        void Stop() {
            watches.clear();
            std::scoped_lock guard(lock);
            shown.clear();
        }
    }

    std::string Person::Summary() const {
        if (signs.empty()) return "nothing found";
        std::vector<std::string> mods;
        for (const Sign& sign : signs) mods.push_back(sign.Label());
        return Join(mods);
    }

    bool Running() { return checker && checker->enabled.load(); }

    std::vector<Person> People() {
        std::scoped_lock guard(lock);
        return shown;
    }

    void Open(std::uint32_t id) { opened = opened == id ? 0 : id; }

    std::uint32_t Opened() { return opened; }

    void Register() {
        checker = &Registry::AddToggle(Category::kChecker, kTitle, "Reads what other players' games send and shows which mods they seem to have", Update, {}, Stop);
        checker->supported = [] { return HasMethod("NetPlayer", "get_objectID", 0); };
    }
}
