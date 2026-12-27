#pragma once

#include <vector>

struct Component;

namespace Silly::Game {
    struct NetPlayer;
}

namespace Silly::Mods {
    void Register();
    void UpdatePlayers();
    void TeleportTo(float x, float y, float z);
    std::vector<::Component*> Creatures();
    std::vector<Game::NetPlayer*> OtherPlayers();
    bool CanHitMonsters();
    void HitMonster(::Component* mob);
    bool NoclipActive();
}
