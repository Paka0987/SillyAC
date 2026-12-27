#include <silly_plugin.hpp>

SILLY_PLUGIN("My First Plugin", "1.0", "Your Name") {
    silly::Number power("Jump Power", 6, 1, 20, 1);
    silly::Switch buzz("Vibrate On Jump", true);

    silly::Toggle("Super Jump", "Press A to jump, also in the air").OnTick([=] {
        if (!silly::Pressed(silly::A)) return;
        silly::Vec3 velocity = silly::Velocity();
        velocity.y = power;
        silly::SetVelocity(velocity);
        if (buzz) silly::Vibrate(false);
    });

    silly::Toggle("Float", "Hold the right grip to float in place").OnTick([] {
        if (silly::Held(silly::RightGrip)) silly::SetVelocity({0, 0, 0});
    });

    silly::AddButton("Throw A Banana", "Throws a banana where your right hand points", [] {
        const silly::Pose hand = silly::RightHand();
        const silly::Vec3 forward = silly::Forward(hand);
        if (!silly::SpawnItem("item_banana", hand.position + forward * 0.4f, forward * 10.0f)) silly::Notify("Join a room first");
    });
}
