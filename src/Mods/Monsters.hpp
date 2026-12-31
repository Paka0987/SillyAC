#pragma once

#include "Game.hpp"

#include <string>

namespace Silly::Monsters {
    inline constexpr const char* kWhyNot = "The game deletes monsters that mods make";

    BNM::Class NewerType();
    bool Newer(::Component* monster);
    bool Ready(::Component* monster);
    bool CanSpawn();
    void Spawn(const std::string& controller, Game::Vector3 position);
    void Tick();
    bool MineAlive();
    void DeleteMine();
    void Forget();
}
