#include "ItemProtect.hpp"

#include "Categories.hpp"
#include "Core.hpp"
#include "Game.hpp"
#include "Weapons.hpp"

#include <memory>
#include <vector>

namespace Silly::ItemProtect {
    using namespace Game;

    namespace {
        constexpr int kAllowOverride = 524288;

        struct Entry {
            std::unique_ptr<Ref<::Component>> network;
            int originalFlags = 0;
        };

        std::vector<Entry> guarded;

        BNM::Class NetworkType() {
            static BNM::Class type("Fusion", "NetworkObject");
            return type;
        }

        BNM::Field<int>& Flags() {
            static BNM::Field<int> field = NetworkType().GetField("Flags");
            return field;
        }

        BNM::Method<void>& Request() {
            static BNM::Method<void> method = NetworkType().GetMethod("RequestStateAuthority", 0);
            return method;
        }

        BNM::Method<bool>& Ours() {
            static BNM::Method<bool> method = NetworkType().GetMethod("get_HasStateAuthority", 0);
            return method;
        }

        ::Component* NetworkOf(::Component* item) {
            if (!item || !item->Alive() || !NetworkType().IsValid()) return nullptr;
            return item->GetComponentInParent(NetworkType().GetMonoType(), true);
        }

        Entry* Find(::Component* network) {
            for (Entry& entry : guarded) if (entry.network->Get() == network) return &entry;
            return nullptr;
        }

        void Clamp(::Component* network) {
            void* raw = static_cast<void*>(network);
            Entry* entry = Find(network);
            if (!entry) {
                guarded.emplace_back();
                entry = &guarded.back();
                entry->network = std::make_unique<Ref<::Component>>();
                entry->network->Set(network);
                entry->originalFlags = Flags().IsValid() ? Flags()[raw].Get() : 0;
            }
            if (Flags().IsValid()) Flags()[raw].Set(entry->originalFlags & ~kAllowOverride);
            if (Ours().IsValid() && !Ours()[network]() && Request().IsValid()) Request()[network]();
        }

        void Release(Entry& entry) {
            ::Component* network = entry.network->Get();
            if (network && Flags().IsValid()) Flags()[static_cast<void*>(network)].Set(entry.originalFlags);
            entry.network->Set(nullptr);
        }

        void Tick() {
            if (!Weapons::CanSeeHeldItems()) return;
            ::Component* current[2] = {nullptr, nullptr};
            for (int i = 0; i < 2; ++i) current[i] = NetworkOf(Weapons::HeldItem(i == 0));
            for (::Component* network : current) if (network) Clamp(network);
            for (Entry& entry : guarded) {
                ::Component* network = entry.network->Get();
                if (!network) continue;
                if (network != current[0] && network != current[1]) Release(entry);
            }
            std::erase_if(guarded, [](const Entry& entry) { return entry.network->Get() == nullptr; });
        }

        void Disable() {
            for (Entry& entry : guarded) Release(entry);
            guarded.clear();
        }

        bool Supported() {
            return NetworkType().IsValid()
                   && NetworkType().GetField("Flags").IsValid()
                   && NetworkType().GetMethod("get_HasStateAuthority", 0).IsValid()
                   && Weapons::CanSeeHeldItems();
        }
    }

    void Register() {
        using namespace Registry;
        AddToggle(Category::kSelf, "Item Protection",
                  "Stops other players' Delete Items Gun and Steal Item Gun from touching items you are holding, by refusing network authority transfer",
                  Tick, {}, Disable).supported = Supported;
    }
}
