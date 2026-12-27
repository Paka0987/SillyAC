#include <silly_plugin.hpp>

#include <cmath>

SILLY_PLUGIN("Item Fountain", "1.0", "SillyStudios") {
    static double next = 0.0;
    static float angle = 0.0f;
    static silly::Vec3 center{0, 0, 0};

    silly::Choice item("Fountain Item", {"Apple", "Banana"});
    silly::Number speed("Items Per Second", 3, 1, 8, 1);

    silly::Toggle("Item Fountain", "Items spray out of the floor in front of you")
            .OnEnable([] {
                const silly::Pose head = silly::Head();
                silly::Vec3 forward = silly::Forward(head);
                forward.y = 0.0f;
                const float length = silly::Length(forward);
                if (length > 0.01f) forward = forward * (1.0f / length);
                center = head.position + forward * 2.0f;
                const auto floor = silly::Raycast(center, {0, -1, 0}, 10.0f);
                if (floor) center = floor->point + silly::Vec3{0.0f, 0.3f, 0.0f};
            })
            .OnTick([=] {
                if (silly::Now() < next) return;
                next = silly::Now() + 1.0 / speed;
                angle += 2.4f;
                const char* items[] = {"item_apple", "item_banana"};
                silly::SpawnItem(items[item.Picked()], center, {std::cos(angle) * 1.5f, 6.0f, std::sin(angle) * 1.5f});
            });
}
