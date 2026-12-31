#include "JoinRandom.hpp"

#include "Categories.hpp"
#include "Core.hpp"
#include "Online.hpp"
#include "Room.hpp"

#include <string>

namespace Silly::JoinRandom {
    namespace {
        double nextCheck = 0.0;
        bool lastOn = false;
        std::string lastCode;
        bool synced = false;

        void Press() {
            if (!Online::Connected()) {
                Runtime::Notify("Join Menu User", "Not online yet, try again in a moment");
                return;
            }
            Online::JoinRandom([](bool worked, const std::string& nameOrProblem, const std::string& code) {
                if (!worked || code.empty()) {
                    Runtime::Notify("Join Menu User", nameOrProblem.empty() ? "No one joinable" : nameOrProblem);
                    return;
                }
                Runtime::Notify("Join Menu User", "Joining " + nameOrProblem + "'s room");
                Room::Join(code);
            });
        }
    }

    void Register() {
        Registry::AddButton(Category::kOnline, "Join Random Menu User",
                "Joins a random room of someone who uses this menu and left Joinable on",
                Press);
    }

    void Tick() {
        const double now = Runtime::Now();
        if (now < nextCheck) return;
        nextCheck = now + 1.0;
        if (!Online::Connected()) {
            synced = false;
            return;
        }
        const bool on = Options::joinable.On();
        const std::string code = Room::Code();
        if (synced && on == lastOn && code == lastCode) return;
        lastOn = on;
        lastCode = code;
        synced = true;
        Online::SetJoinable(on, on ? code : "");
    }
}
