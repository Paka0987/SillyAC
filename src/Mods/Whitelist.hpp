#pragma once

#include "Game.hpp"

#include <string>
#include <vector>

namespace Silly::Whitelist {
    void Register();
    std::string Target();
    void SetTarget(const std::string& name);
    Game::NetPlayer* Resolve();
    void SpawnItemAtHand();
    void SpawnPrefabAtHand();
}
