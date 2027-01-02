#pragma once

#include "Game.hpp"

#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace Silly {
    struct PhotonCard {
        std::string nickname;
        std::vector<std::pair<std::string, std::string>> properties;

        static std::optional<PhotonCard> InRoom(Game::NetPlayer* person);
        static std::optional<PhotonCard> InVoice(Game::NetPlayer* person);
        static std::set<std::string> MyKeys();
    };
}
