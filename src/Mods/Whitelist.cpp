#include "Whitelist.hpp"

#include "Categories.hpp"
#include "Core.hpp"
#include "Data.hpp"
#include "Game.hpp"
#include "ItemMods.hpp"
#include "Mods.hpp"
#include "Motion.hpp"
#include "Prefabs.hpp"

#include <string>

namespace Silly::Whitelist {
    using namespace Game;

    namespace {
        constexpr const char* kKey = "whitelist_target";

        ::Transform* Hand(NetPlayer* other) {
            ::Transform* hand = other ? other->Part("handRight") : nullptr;
            return hand && hand->Alive() ? hand : nullptr;
        }
    }

    std::string Target() { return Config::Note(kKey); }

    void SetTarget(const std::string& name) {
        Config::SetNote(kKey, name);
        Runtime::Notify("Whitelist", name.empty() ? "No target" : "Target: " + name);
    }

    NetPlayer* Resolve() {
        const std::string name = Target();
        if (name.empty()) return nullptr;
        for (NetPlayer* other : Mods::OtherPlayers()) {
            if (other && other->DisplayName() == name) return other;
        }
        return nullptr;
    }

    void SpawnItemAtHand() {
        NetPlayer* other = Resolve();
        if (!other) { Runtime::Notify("Whitelist", "Target is not in this room"); return; }
        ::Transform* hand = Hand(other);
        if (!hand) { Runtime::Notify("Whitelist", "Can't find their hand"); return; }
        const Vector3 position = hand->GetPosition() + kUp * 0.18f;
        const std::string& id = Data::items[Options::item.Int()];
        if (!ItemMods::Spawn(id, position, Quaternion())) {
            Runtime::Notify("Whitelist", "Spawn failed");
            return;
        }
        Runtime::Notify("Whitelist", id + " above " + other->DisplayName() + "'s hand");
    }

    void SpawnPrefabAtHand() {
        NetPlayer* other = Resolve();
        if (!other) { Runtime::Notify("Whitelist", "Target is not in this room"); return; }
        ::Transform* hand = Hand(other);
        if (!hand) { Runtime::Notify("Whitelist", "Can't find their hand"); return; }
        const Vector3 position = hand->GetPosition() + kUp * 0.18f;
        const std::string& id = Data::prefabs[Options::prefab.Int()];
        if (!Prefabs::Spawn(id, position, Quaternion())) {
            Runtime::Notify("Whitelist", "Spawn failed");
            return;
        }
        Runtime::Notify("Whitelist", id + " above " + other->DisplayName() + "'s hand");
    }

    void Register() {
        Registry::AddButton(Category::kWhitelist, "Whitelist Spawn Picked Item At Hand",
                             "Spawns the item picked in Item Settings above the target's right hand", SpawnItemAtHand);
        Registry::AddButton(Category::kWhitelist, "Whitelist Spawn Picked Prefab At Hand",
                             "Spawns the prefab picked in Prefab List above the target's right hand", SpawnPrefabAtHand);
    }
}
