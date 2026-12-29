#pragma once

#include "Game.hpp"

namespace Silly::Weapons {
    void Register();
    void InstallHooks();
    ::Component* HeldItem(bool left);
    ::Component* Part(::Component* item, const char* type);
    bool CanSeeHeldItems();
    int LoadedBullets(::Component* revolver);
    int FullCylinder(::Component* revolver);
    bool HasFlare(::Component* gun);
}
