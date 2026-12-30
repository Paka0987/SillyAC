#pragma once

#include "Game.hpp"

#include <functional>

namespace Silly::Hurt {
    bool Supported();
    bool Active();
    int Damage();
    bool Ready(Game::NetPlayer* who);
    int AtPoint(Vector3 centre, float radius);
    int AlongBeam(Vector3 from, Vector3 to, float radius);
    int Scan(const std::function<bool(Game::NetPlayer*, Vector3)>& inside);
    void One(Game::NetPlayer* who, Vector3 point, Vector3 force);
    void Kill(Game::NetPlayer* who);
    void Clear();
}
