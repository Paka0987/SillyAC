#include <silly_plugin.hpp>

#include <cstdio>

SILLY_PLUGIN("Hand Lasers", "1.0", "SillyStudios") {
    silly::Choice color("Laser Color", {"Blue", "Pink", "Green"});
    silly::Number range("Laser Range", 50, 5, 200, 5);
    silly::Switch distance("Show Distance", true);

    silly::Toggle("Hand Lasers", "Lasers from both hands that show how far things are").OnTick([=] {
        const silly::Color colors[] = {{0.4f, 0.55f, 1.0f}, {1.0f, 0.4f, 0.7f}, {0.4f, 1.0f, 0.5f}};
        const silly::Color picked = colors[color.Picked()];
        for (const bool left : {true, false}) {
            const silly::Pose hand = silly::Hand(left);
            const silly::Vec3 forward = silly::Forward(hand);
            const auto hit = silly::Raycast(hand.position, forward, range);
            const silly::Vec3 end = hit ? hit->point : hand.position + forward * range;
            silly::Beam(hand.position, end, 0.01f, picked);
            if (!hit || !distance) continue;
            char text[24];
            std::snprintf(text, sizeof text, "%.1f m", hit->distance);
            silly::Label(text, end + silly::Vec3{0.0f, 0.12f, 0.0f}, 0.05f + hit->distance * 0.02f, picked);
        }
    });
}
