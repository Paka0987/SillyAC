#pragma once

#include "Game.hpp"

#include <string>

namespace Silly::Monsters {
    bool CanSpawn();
    void Spawn(const std::string& controller, Game::Vector3 position);
    void Tick();
}
