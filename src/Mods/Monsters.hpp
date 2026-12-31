#pragma once

#include "Game.hpp"

namespace Silly::Monsters {
    BNM::Class NewerType();
    bool Newer(::Component* monster);
    bool Ready(::Component* monster);
}
