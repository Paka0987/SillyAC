#include <silly_plugin.hpp>

#include <cstdio>

SILLY_PLUGIN("Friend Finder", "1.0", "SillyStudios") {
    silly::Toggle("Friend Finder", "Shows the closest player over your left hand and points at them").OnTick([] {
        const silly::Pose hand = silly::LeftHand();
        const silly::Vec3 above = hand.position + silly::Vec3{0.0f, 0.15f, 0.0f};
        const auto players = silly::Players();
        if (players.empty()) {
            silly::Label("Nobody is here", above, 0.05f);
            return;
        }
        const silly::Player* closest = &players.front();
        for (const silly::Player& player : players) {
            if (player.distance < closest->distance) closest = &player;
        }
        char text[96];
        std::snprintf(text, sizeof text, "%s %.0f m", closest->name, closest->distance);
        silly::Label(text, above, 0.05f, {0.6f, 0.9f, 1.0f});
        const silly::Vec3 way = closest->position - hand.position;
        const float length = silly::Length(way);
        if (length > 0.5f) silly::Beam(hand.position, hand.position + way * (0.3f / length), 0.01f, {0.6f, 0.9f, 1.0f});
    });
}
