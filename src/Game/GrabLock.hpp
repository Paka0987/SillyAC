#pragma once

#include "Game.hpp"

namespace Silly::GrabLock {
    bool Supported();
    ::Component* Lockable(::Component* object);
    bool UsedByGame(::Component* item);
    void Lock(::Component* item, float seconds);
}
