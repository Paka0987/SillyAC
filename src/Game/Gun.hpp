#pragma once

#include "Game.hpp"

#include <functional>
#include <string>
#include <vector>

namespace Silly {
    inline const std::vector<std::string> kGunNames = {
            "Laser Pointer", "Teleport Gun", "Fly Towards Gun", "Item Gun", "Effect Gun", "Prefab Gun", "Prefab Delete Gun",
            "Random Item Gun", "Projectile Gun", "Builder Mode", "Air Strike", "Tracking Missiles", "Loot Gun", "Rig Gun", "Rock Printer",
            "Delete Items Gun", "Steal Item Gun", "Launch Gun", "Menu User App Quit Gun",
    };

    class Gun {
    public:
        using Action = std::function<void(const Game::RaycastHit&)>;

        void Tick(float repeatDelay, const Action& action, bool needsHit = true);
        void Hide();
        const Game::RaycastHit* Target() const { return aimed ? &target : nullptr; }
        bool Aiming() const { return aiming; }
        Game::Vector3 From() const { return from; }
        Game::Vector3 Toward() const { return toward; }

    private:
        Game::Line line;
        Game::Ref<::GameObject> pointer;
        double nextShot = 0.0;
        bool wasFiring = false;
        bool aimed = false;
        bool aiming = false;
        Game::Vector3 from;
        Game::Vector3 toward;
        Game::RaycastHit target;
    };
}
