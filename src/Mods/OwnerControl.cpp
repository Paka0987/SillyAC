#include "OwnerControl.hpp"

#include "Categories.hpp"
#include "Core.hpp"
#include "Game.hpp"
#include "MenuUsers.hpp"
#include "Online.hpp"

#include <algorithm>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace Silly::OwnerControl {
    using namespace Game;

    namespace {
        std::vector<std::string> modNames;
        Setting* target = nullptr;
        Setting* pick = nullptr;

        bool IsOwner() { return Online::Role() == Online::kOwner; }

        std::pair<std::uint32_t, std::string> Resolve() {
            const auto people = MenuUsers::InRoom();
            if (!target || people.empty()) return {};
            const int index = std::clamp(target->Int(), 0, static_cast<int>(people.size()) - 1);
            return people[index];
        }

        std::string PickedMod() {
            if (!pick || modNames.empty()) return "";
            return modNames[std::clamp(pick->Int(), 0, static_cast<int>(modNames.size()) - 1)];
        }

        void Send(bool on) {
            const auto [net, name] = Resolve();
            if (!net) {
                Runtime::Notify("Owner", "No menu user picked");
                return;
            }
            const std::string mod = PickedMod();
            if (mod.empty()) {
                Runtime::Notify("Owner", "No mod picked");
                return;
            }
            const std::string payload = std::string("set:") + mod + ":" + (on ? "on" : "off");
            const std::string room = MenuUsers::RoomKey();
            Online::OwnerPoke(net, room, payload, [name, mod, on](bool worked, const std::string& problem) {
                if (worked) Runtime::Notify("Owner", (on ? "Enabled " : "Disabled ") + mod + " on " + name);
                else Runtime::Notify("Owner", problem);
            });
        }

        void SendOn() { Send(true); }
        void SendOff() { Send(false); }

        void ShowTarget() {
            const auto [net, name] = Resolve();
            if (!net) Runtime::Notify("Owner", "No menu user picked");
            else Runtime::Notify("Owner", "Target is " + name);
        }

        void Grant(int role, const char* readable) {
            const auto [net, name] = Resolve();
            if (!net) {
                Runtime::Notify("Owner", "No menu user picked");
                return;
            }
            const std::string room = MenuUsers::RoomKey();
            Online::OwnerGrant(net, room, role, [name, readable](bool worked, const std::string& problem) {
                if (worked) Runtime::Notify("Owner", std::string(readable) + " set on " + name);
                else Runtime::Notify("Owner", problem);
            });
        }

        void GrantPlayer() { Grant(0, "Player"); }
        void GrantTester() { Grant(1, "Beta Tester"); }
        void GrantHost() { Grant(2, "Event Host"); }
        void GrantAdmin() { Grant(3, "Admin"); }
        void GrantVIP() { Grant(5, "VIP"); }
        void GrantCoolPerson() { Grant(6, "Cool Person"); }

        void Apply(const std::string& by, const std::string& payload) {
            if (payload == "quit") {
                Runtime::Notify("Owner", by + " closed your app");
                ::Application::Quit();
                return;
            }
            const std::string prefix = "set:";
            if (payload.compare(0, prefix.size(), prefix) != 0) return;
            const std::string rest = payload.substr(prefix.size());
            const auto colon = rest.rfind(':');
            if (colon == std::string::npos) return;
            const std::string modName = rest.substr(0, colon);
            const std::string state = rest.substr(colon + 1);
            const bool on = state == "on";
            for (const auto& mod : Registry::Mods()) {
                if (mod->name != modName) continue;
                Runtime::SetEnabled(*mod, on, false);
                Runtime::Notify("Owner", by + (on ? " turned on " : " turned off ") + modName);
                return;
            }
        }

        void BuildModList() {
            modNames.clear();
            for (const auto& mod : Registry::Mods()) {
                if (mod->type == ModType::Togglable) modNames.push_back(mod->name);
            }
            std::sort(modNames.begin(), modNames.end());
        }
    }

    void Register() {
        Online::SetHeard(Apply);
        BuildModList();
        std::vector<std::string> empty = {"(none)"};
        target = &Registry::AddSetting(std::make_unique<Setting>(
                "owner_target", "Owner: Target Menu User Slot", "Online", SettingKind::Integer,
                0.0f, 0.0f, 63.0f, 1.0f, std::move(empty)));
        pick = &Registry::AddSetting(std::make_unique<Setting>(
                "owner_mod", "Owner: Mod", "Online", SettingKind::Choice,
                0.0f, 0.0f, static_cast<float>(std::max<std::size_t>(modNames.size(), 1) - 1), 1.0f, modNames));
        Mod& showMod = Registry::AddButton(Category::kOnline, "Owner Pick Target", "Shows the name of the menu user in the picked slot", ShowTarget);
        Mod& onMod = Registry::AddButton(Category::kOnline, "Owner Turn Mod On", "Turns the picked mod on for the picked menu user", SendOn);
        Mod& offMod = Registry::AddButton(Category::kOnline, "Owner Turn Mod Off", "Turns the picked mod off for the picked menu user", SendOff);
        Mod& grantTester = Registry::AddButton(Category::kOnline, "Owner Grant Beta Tester", "Promotes the picked menu user to beta tester", GrantTester);
        Mod& grantHost = Registry::AddButton(Category::kOnline, "Owner Grant Event Host", "Promotes the picked menu user to event host", GrantHost);
        Mod& grantAdmin = Registry::AddButton(Category::kOnline, "Owner Grant Admin", "Promotes the picked menu user to admin", GrantAdmin);
        Mod& grantVIP = Registry::AddButton(Category::kOnline, "Owner Grant VIP", "Gives the picked menu user the VIP label", GrantVIP);
        Mod& grantCool = Registry::AddButton(Category::kOnline, "Owner Grant Cool Person", "Gives the picked menu user the Cool Person label", GrantCoolPerson);
        Mod& grantPlayer = Registry::AddButton(Category::kOnline, "Owner Remove Role", "Takes any role back from the picked menu user", GrantPlayer);
        showMod.shown = IsOwner;
        onMod.shown = IsOwner;
        offMod.shown = IsOwner;
        grantTester.shown = IsOwner;
        grantHost.shown = IsOwner;
        grantAdmin.shown = IsOwner;
        grantVIP.shown = IsOwner;
        grantCool.shown = IsOwner;
        grantPlayer.shown = IsOwner;
    }
}
