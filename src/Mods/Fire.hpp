#pragma once

#include "Game.hpp"

namespace Silly::Fire {
    bool Supported();
    void Light(Game::Vector3 position, float size, float seconds);
    void PutOut(Game::Vector3 from, Game::Vector3 to, float radius);
}
