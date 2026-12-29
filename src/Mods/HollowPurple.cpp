#include "HollowPurple.hpp"
#include "Core.hpp"
#include "Game.hpp"
#include "Orb.hpp"
#include "Sound.hpp"

#include <algorithm>
#include <cmath>
#include <exception>

namespace Silly::HollowPurple {
    using namespace Game;

    namespace {
        constexpr int kRedHue = 0;
        constexpr int kBlueHue = 170;
        constexpr int kPurpleHue = 200;
        constexpr float kOrbSize = 0.35f;
        constexpr float kPurpleSize = 1.0f;
        constexpr float kSmallest = -1.0f;

        Orb red;
        Orb blue;
        bool active = false;
        double started = 0.0;
        Vector3 centre;
        Vector3 right;
        Vector3 launch;
        Vector3 parkedRed;
        Vector3 parkedBlue;

        float Clamp01(float value) { return std::clamp(value, 0.0f, 1.0f); }

        float Smooth(float value) {
            value = Clamp01(value);
            return value * value * (3.0f - 2.0f * value);
        }

        float Pop(float value) {
            constexpr float overshoot = 1.70158f;
            value = Clamp01(value) - 1.0f;
            return value * value * ((overshoot + 1.0f) * value + overshoot) + 1.0f;
        }

        float Distance(Vector3 origin, Vector3 direction, float limit) {
            RaycastHit hit;
            return Raycast(origin, direction, hit, limit, kMapLayers) ? hit.distance : -1.0f;
        }

        void Stop() {
            active = false;
            red.Remove();
            blue.Remove();
        }

        void Animate(float time) {
            const auto between = [](Vector3 from, Vector3 to, float amount) { return Vector3::Lerp(from, to, amount); };
            const float approach = Smooth((time - 3.2f) / 5.0f);
            const auto appear = [](float since) { return Pop(since * 4.0f) * (kOrbSize - kSmallest) + kSmallest; };
            Vector3 position = parkedBlue;
            if (time >= 2.4f && time < 8.6f) {
                position = between(centre + right * 0.9f, centre + right * 0.12f, approach);
                if (time > 8.2f) position = between(position, centre, Smooth((time - 8.2f) / 0.4f));
            } else if (time >= 8.6f && time < 10.3f) {
                position = centre;
            } else if (time >= 10.3f) {
                const float flight = time - 10.3f;
                position = centre + launch * ((1.0f - std::exp(flight * -0.55f)) * 13.5f + flight * 4.0f);
            }
            blue.Place(position);
            if (time < 2.4f) blue.Style(kBlueHue, kSmallest);
            else if (time < 8.6f) blue.Style(kBlueHue, appear(time - 2.4f));
            else blue.Style(kPurpleHue, kOrbSize + (kPurpleSize - kOrbSize) * Smooth((time - 8.6f) / 0.8f));

            if (time < 0.5f) {
                red.Place(parkedRed);
                red.Style(kRedHue, kSmallest);
            } else if (time < 8.4f) {
                red.Place(between(centre - right * 0.9f, centre - right * 0.12f, approach));
                red.Style(kRedHue, appear(time - 0.5f));
            } else {
                red.Place(position);
                red.Style(kPurpleHue, blue.size);
            }
        }

        void Aim() {
            ::Transform* head = player->Head();
            const Vector3 up(0.0f, 1.0f, 0.0f);
            const auto flatten = [](Vector3 value) {
                value.y = 0.0f;
                return value.sqrMagnitude() > 0.0001f ? Vector3::Normalize(value) : Vector3(0.0f, 0.0f, 1.0f);
            };
            const Vector3 forward = Vector3::Normalize(head->GetForward());
            const Vector3 flat = flatten(forward);
            launch = forward.y < 0.0f ? flat : forward;
            right = Vector3(flat.z, 0.0f, -flat.x);
            const Vector3 origin = head->GetPosition();
            const float wall = Distance(origin + launch * 0.3f, launch, 2.2f);
            const float reach = wall < 0.0f ? 1.6f : std::max(0.6f, wall - 0.3f);
            centre = origin + launch * reach - up * 0.15f;
            const float drop = Distance(centre + up * 0.5f, up * -1.0f, 8.0f);
            if (drop >= 0.0f) centre.y = std::max(centre.y, centre.y + 0.5f - drop + 1.6f);
            parkedRed = centre + Vector3(-0.6f, 40.0f, 0.0f);
            parkedBlue = centre + Vector3(0.6f, 40.0f, 0.0f);
        }
    }

    bool Supported() { return Orb::Supported(); }

    void Cast() {
        Stop();
        Aim();
        if (!red.Make(parkedRed) || !blue.Make(parkedBlue)) {
            Stop();
            Runtime::Notify("Hollow Purple", "Could not spawn the balls, join a room first");
            return;
        }
        started = Runtime::Now();
        active = true;
        SoundBoard::PlayBuiltIn("Purple Blast");
    }

    void Tick() {
        if (!active) return;
        const auto time = static_cast<float>(Runtime::Now() - started);
        try {
            if (time < 14.0f) Animate(time);
            else Stop();
        } catch (const std::exception& error) {
            Stop();
            Runtime::Notify("Hollow Purple stopped", error.what());
        }
    }
}
