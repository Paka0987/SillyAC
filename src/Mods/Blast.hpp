#pragma once

#include "Game.hpp"

namespace Silly::Blast {
    void Out(Game::Vector3 from, float range, float speed, float twist = 0.0f);
    void Tick();
}
