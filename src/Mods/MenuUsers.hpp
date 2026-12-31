#pragma once

#include "Game.hpp"

#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace Silly::MenuUsers {
    void Register();
    void Tick();
    void Update(const std::vector<Game::NetPlayer*>& others);
    int Role(Game::NetPlayer* other);
    std::vector<std::pair<std::uint32_t, std::string>> InRoom();
    std::string RoomKey();
}
