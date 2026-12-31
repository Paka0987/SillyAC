#include "Monsters.hpp"
#include "Core.hpp"
#include "ItemMods.hpp"
#include "MobAccess.hpp"
#include "Prefabs.hpp"
#include "SpawnGuard.hpp"

#include <cmath>
#include <list>
#include <memory>
#include <optional>
#include <set>

namespace Silly::Monsters {
    using namespace Game;

    namespace {
        constexpr double kSearchTime = 3.0;
        constexpr double kSearchDelay = 0.25;
        constexpr float kSearchRange = 4.0f;
        constexpr const char* kCrashes = "FakeGorilla";

        struct SpawnOperation {
            void* runner = nullptr;
            void* status = nullptr;
            void* value = nullptr;
        };

        struct Arrival {
            Vector3 position;
            double expires = 0.0;
        };

        std::list<Arrival> arrivals;
        std::set<void*> known;
        std::unique_ptr<Ref<::Component>> mine;
        double nextSearch = 0.0;

        BNM::Class MobType() {
            static const BNM::Class type = Find("MobController");
            return type;
        }

        BNM::Method<SpawnOperation>& Spawner() {
            static BNM::Method<SpawnOperation> method = Find("PrefabGenerator").GetMethod(
                "SpawnMobAsync", {"mobID", "position", "rotation", "onBeforeSpawned", "onCompleted", "spawnSource"});
            return method;
        }

        BNM::Method<Il2CppObject*>& MobPrefab() {
            static BNM::Method<Il2CppObject*> method = Find("PrefabGenerator").GetMethod("GetMobPrefab", 1);
            return method;
        }

        BNM::Method<std::uint32_t>& PrefabNetId() {
            static BNM::Method<std::uint32_t> method = BNM::Class("Fusion", "NetworkObject").GetMethod("get_Id", 0);
            return method;
        }

        BNM::Method<void>& AllowMob() {
            static BNM::Method<void> method = Find("MobSpawnValidator").GetMethod("AddAllowMob", 1);
            return method;
        }

        bool (*originalIsAllowed)(std::uint32_t) = nullptr;

        bool IsAllowedHook(std::uint32_t) { return true; }

        void ArmValidatorBypass() {
            static bool armed = false;
            if (armed) return;
            BNM::Class validator = Find("MobSpawnValidator");
            if (!validator.IsValid()) { armed = true; return; }
            auto method = validator.GetMethod("IsMobAllowed", 1);
            if (method.IsValid()) BNM::BasicHook(method, &IsAllowedHook, originalIsAllowed);
            armed = true;
        }

        void Whitelist(BNM::Types::byte id) {
            if (!AllowMob().IsValid() || !MobPrefab().IsValid() || !PrefabNetId().IsValid()) return;
            Il2CppObject* prefab = MobPrefab()(id);
            if (!prefab) return;
            auto* component = reinterpret_cast<::Component*>(prefab);
            if (!component || !component->Alive()) return;
            const std::uint32_t netId = PrefabNetId()[component]();
            AllowMob()(netId);
        }

        std::string Name(const std::string& controller) {
            constexpr std::string_view suffix = "Controller";
            if (controller == "GiantController") return "GiantThrower";
            return controller.ends_with(suffix) ? controller.substr(0, controller.size() - suffix.size()) : controller;
        }

        std::optional<BNM::Types::byte> Id(const std::string& name) {
            static const BNM::Class type = Find("MobID");
            if (!type.IsValid()) return std::nullopt;
            const BNM::Field<BNM::Types::byte> field = type.GetField(name);
            if (!field.IsValid()) return std::nullopt;
            return field.Get();
        }

        void Remember() {
            known.clear();
            for (UnityObject* object : Objects(MobType())) known.insert(object);
        }

        bool MineLive() {
            if (!mine) return false;
            ::Component* object = mine->Get();
            return object && object->Alive();
        }
    }

    BNM::Class NewerType() {
        static const BNM::Class type("AnimalCompany.Monsters", "Monster", BNM::Image("AnimalCompany.dll"));
        return type;
    }

    bool Newer(::Component* monster) { return NewerType().IsValid() && BNM::IsA(monster, NewerType()); }

    bool Ready(::Component* monster) {
        static BNM::Method<bool> spawned = Find("NetworkExtensions").GetMethod("IsSpawned", 1);
        return !spawned.IsValid() || spawned(monster);
    }

    bool CanSpawn() {
        return Spawner().IsValid() && Find("MobID").IsValid();
    }

    bool MineAlive() { return MineLive(); }

    void Forget() {
        if (mine) mine->Set(nullptr);
        mine.reset();
        arrivals.clear();
    }

    void DeleteMine() {
        if (!MineLive()) {
            Runtime::Notify("Mob Access", "You have no monster to delete");
            return;
        }
        Prefabs::Remove(mine->Get());
        mine->Set(nullptr);
        mine.reset();
        arrivals.clear();
    }

    void Spawn(const std::string& controller, Vector3 position) {
        if (!MobAccess::Unlocked()) {
            Runtime::Notify("Mob Access", "Locked, unlock it in Monsters first");
            return;
        }
        if (MineLive()) {
            Runtime::Notify("Mob Access", "You already have one monster, delete it first");
            return;
        }
        if (!arrivals.empty()) {
            Runtime::Notify("Mob Access", "A monster is still arriving, wait");
            return;
        }
        const std::string name = Name(controller);
        const auto id = Id(name);
        if (!id || name == kCrashes) {
            Runtime::Notify("Cannot spawn " + name, "The game has no safe way to spawn this one");
            return;
        }
        if (!SpawnGuard::Begin(name)) return;
        Remember();
        ArmValidatorBypass();
        Whitelist(*id);
        void* const none = nullptr;
        const SpawnOperation operation = Spawner()(*id, position, Quaternion(0.0f, 0.0f, 0.0f, 1.0f), none, none, none);
        if (!operation.runner && !operation.value) {
            Runtime::Notify("Could not spawn " + name, "The game does not allow it here");
            return;
        }
        arrivals.push_back({position, Runtime::Now() + kSearchTime});
    }

    void Tick() {
        const double now = Runtime::Now();
        if (mine && !MineLive()) mine.reset();
        if (arrivals.empty() || now < nextSearch) return;
        nextSearch = now + kSearchDelay;
        for (UnityObject* object : Objects(MobType())) {
            auto* monster = reinterpret_cast<::Component*>(object);
            if (!monster || !monster->Alive() || known.contains(monster) || !Prefabs::Mine(monster)) continue;
            const Vector3 position = monster->GetTransform()->GetPosition();
            for (auto arrival = arrivals.begin(); arrival != arrivals.end(); ++arrival) {
                if (Vector3::Distance(arrival->position, position) > kSearchRange) continue;
                known.insert(monster);
                Prefabs::Track(object);
                ItemMods::Hold(monster);
                if (!mine) mine = std::make_unique<Ref<::Component>>();
                mine->Set(monster);
                arrivals.erase(arrival);
                break;
            }
        }
        arrivals.remove_if([now](const Arrival& arrival) { return now >= arrival.expires; });
    }
}
