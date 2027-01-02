#pragma once

#include "Game.hpp"

#include <string>

namespace Silly::RoomHost {
    struct Status {
        std::string code;
        std::string host;
        bool mine = false;
        bool open = true;

        std::string Who() const;
    };

    Status Now();
    int NumberOf(Game::NetPlayer* person);
    Game::Il2CppObject* Client(Game::Il2CppObject* runner);
    bool Asking(int number);
    void Give(int number, const std::string& name);
    void Register();
    void Tick();
    void InstallHooks();
}
