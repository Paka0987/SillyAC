#pragma once

#include "Game.hpp"

namespace Silly::Weapons {
    void Register();
    void InstallHooks();
    ::Component* HeldItem(bool left);
    bool CanSeeHeldItems();
}
