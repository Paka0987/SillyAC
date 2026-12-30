#include "BlackHole.hpp"
#include "Categories.hpp"
#include "Core.hpp"
#include "Drive.hpp"
#include "Hurt.hpp"
#include "Loot.hpp"
#include "Motion.hpp"
#include "Prefabs.hpp"
#include "Prop.hpp"
#include "SpawnPace.hpp"
#include "Swarm.hpp"
#include "WingShape.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <exception>
#include <string>
#include <vector>

namespace Silly::BlackHole {
    using namespace Game;

    namespace {
        constexpr const char* kTitle = "Item Black Hole";
        constexpr const char* kCoreItem = "item_upsidedown_loot";
        constexpr const char* kDiscItem = "item_ring_buoy";
        constexpr const char* kSparkItem = "item_glowstick";
        constexpr int kPurple = 200;
        constexpr int kStrong = 127;
        constexpr int kVoid = 180;
        constexpr int kBurst = 191;
        constexpr int kMostTries = 2;
        constexpr float kFullTurn = 6.2831853f;
        constexpr float kCoreWidth = 0.24f;
        constexpr float kDiscWidth = 0.72f;
        constexpr float kThrowSpeed = 12.0f;
        constexpr float kThrowDistance = 10.0f;
        constexpr float kOrbit = 1.6f;
        constexpr float kSmall = 0.3f;
        constexpr float kLarge = 0.6f;
        constexpr double kCrushTime = 0.8;
        constexpr double kBlastTime = 0.6;
        constexpr double kCollectGap = 0.5;
        constexpr double kBuildGap = 0.05;
        constexpr float kLeaveDistance = 80.0f;

        enum class Phase { Off, Flying, Pulling, Crushing, Blasting };

        struct Part {
            Prop prop;
            ItemShape shape;
            int tries = 0;
        };

        std::array<Part, 3> cores;
        std::array<Part, 8> sparks;
        Part disc;
        Swarm caught;
        Ref<::GameObject> ball;
        Line outline;
        Phase phase = Phase::Off;
        Vector3 centre;
        Vector3 direction;
        float travelled = 0.0f;
        double opened = 0.0;
        double changed = 0.0;
        double nextCollect = 0.0;
        double nextBuild = 0.0;
        int thrown = 0;

        void Become(Phase next) {
            phase = next;
            changed = Runtime::Now();
        }

        void Vanish() {
            for (Part& part : cores) part.prop.Remove();
            for (Part& part : sparks) part.prop.Remove();
            disc.prop.Remove();
            ball.Destroy();
            outline.Hide();
        }

        void Close() {
            Vanish();
            caught.Release();
            phase = Phase::Off;
        }

        bool Own(::Component* item) {
            const auto same = [item](const Part& part) { return part.prop.Is(item); };
            return std::any_of(cores.begin(), cores.end(), same) || std::any_of(sparks.begin(), sparks.end(), same) || same(disc);
        }

        void Build() {
            const double now = Runtime::Now();
            if (now < nextBuild || !SpawnPace::Ready()) return;
            const auto make = [now](Part& part, const char* id, int hue, int strength) {
                if (part.prop.Alive() || part.tries >= kMostTries) return false;
                ++part.tries;
                nextBuild = now + kBuildGap;
                if (part.prop.Make(id, centre, hue, strength, -1.0f)) part.shape = Measure(part.prop.object.Get());
                return true;
            };
            for (Part& part : cores) if (make(part, kCoreItem, 0, 0)) return;
            if (phase == Phase::Flying || make(disc, kDiscItem, kPurple, kStrong)) return;
            for (Part& part : sparks) if (make(part, kSparkItem, kPurple, kStrong)) return;
        }

        void Draw(float size) {
            const float time = static_cast<float>(Runtime::Now() - opened);
            ::GameObject* sphere = ball.Get();
            if (!sphere) {
                sphere = Primitive(::PrimitiveType::Sphere, centre, Quaternion(0.0f, 0.0f, 0.0f, 1.0f), Vector3(size, size, size), Color(0.0f, 0.0f, 0.0f, 1.0f), false);
                ball.Set(sphere);
            }
            sphere->GetTransform()->SetPosition(centre);
            sphere->GetTransform()->SetLocalScale(Vector3(size, size, size));
            std::vector<Vector3> points;
            for (int i = 0; i <= 32; ++i) {
                const float angle = static_cast<float>(i) * kFullTurn / 32.0f;
                points.push_back(centre + Vector3(std::cos(angle), std::sin(angle + time * 2.0f) * 0.25f, std::sin(angle)) * (size * 0.9f));
            }
            outline.Draw(points, 0.03f, Color(0.6f, 0.1f, 1.0f, 1.0f), false);
        }

        void Show(float size) {
            const float time = static_cast<float>(Runtime::Now() - opened);
            const Vector3 axes[] = {{1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 1.0f}};
            const Quaternion tilt = Spin(kUp, time * 0.6f) * Spin(axes[0], 0.4f);
            bool real = false;
            for (std::size_t i = 0; i < cores.size(); ++i) {
                Prop& core = cores[i].prop;
                core.Resize(Prop::SizeFor(size / kCoreWidth));
                real = core.Move(centre, Spin(axes[(i + 1) % 3], time * 5.0f + static_cast<float>(i) * 2.1f) * Spin(axes[i], static_cast<float>(i) * 1.6f)) || real;
            }
            disc.prop.Resize(Prop::SizeFor(size * 2.4f / kDiscWidth));
            disc.prop.Move(centre, tilt * Spin(kUp, time * 6.0f));
            const float radius = size * 1.75f;
            for (std::size_t i = 0; i < sparks.size(); ++i) {
                const float angle = static_cast<float>(i) * kFullTurn / static_cast<float>(sparks.size()) + time * 4.5f;
                const Quaternion turn = tilt * Spin(kUp, -angle);
                sparks[i].prop.Resize(Prop::SizeFor(size / kLarge));
                sparks[i].prop.Move(centre + turn * Vector3(radius, 0.0f, 0.0f), turn * Wings::Turn(sparks[i].shape.axis, axes[2]));
            }
            if (real) {
                ball.Destroy();
                outline.Hide();
            } else {
                Draw(size);
            }
        }

        void Collect() {
            const double now = Runtime::Now();
            if (now < nextCollect) return;
            nextCollect = now + kCollectGap;
            caught.Collect(centre, Options::holeRadius.Float(), static_cast<std::size_t>(Options::holeCount.Int()), Own);
        }

        void Open() {
            Become(Phase::Pulling);
            PlayEffect(kVoid, centre, Quaternion());
            nextCollect = 0.0;
            Collect();
            if (caught.Empty()) Runtime::Notify(kTitle, "There are no loose items nearby to pull in");
        }

        void Fly() {
            const float step = kThrowSpeed * DeltaTime();
            RaycastHit hit;
            if (FindWall(centre, direction, hit, step + 0.8f)) {
                centre = hit.point + hit.normal * 1.2f;
                Open();
                return;
            }
            centre = centre + direction * step;
            travelled += step;
            if (travelled >= kThrowDistance) Open();
        }

        Vector3 Pull(Vector3 position, float time) {
            const Vector3 path = centre - position;
            const float distance = std::max(path.magnitude(), 0.01f);
            const Vector3 inward = path / distance;
            if (phase == Phase::Crushing) return inward * std::min(distance * 10.0f, 15.0f);
            const Vector3 around = Vector3::Cross(kUp, inward);
            const float speed = std::min(3.0f + time * 4.0f, 14.0f);
            if (distance > kOrbit) return inward * speed + around * (speed * 0.6f);
            return around * 6.0f + inward * ((distance - kOrbit * 0.8f) * 6.0f);
        }

        void Blast() {
            caught.Fling([](Vector3 position) {
                const float angle = static_cast<float>(thrown++) * 2.4f;
                return Swarm::MissPlayers(position, Vector3::Normalize(Vector3(std::cos(angle), 0.35f, std::sin(angle))) * Options::holeBlast.Float());
            });
        }

        void Throw() {
            if (phase != Phase::Off) {
                Runtime::Notify(kTitle, "One is already open");
                return;
            }
            ::Transform* head = player->Head();
            direction = Vector3::Normalize(head->GetForward());
            centre = head->GetPosition() + direction * 0.6f;
            travelled = 0.0f;
            thrown = 0;
            nextBuild = 0.0;
            for (Part& part : cores) part.tries = 0;
            for (Part& part : sparks) part.tries = 0;
            disc.tries = 0;
            opened = Runtime::Now();
            Become(Phase::Flying);
        }

        void Run() {
            if (Vector3::Distance(player->Head()->GetPosition(), centre) > kLeaveDistance) {
                Close();
                return;
            }
            const double since = Runtime::Now() - changed;
            const float time = static_cast<float>(since);
            const float length = Options::holeTime.Float();
            if (phase == Phase::Blasting) {
                Blast();
                if (since >= kBlastTime) Close();
                return;
            }
            Build();
            if (phase == Phase::Flying) {
                Show(kSmall);
                Fly();
                return;
            }
            if (phase == Phase::Pulling) Collect();
            caught.Move([time](Vector3 position) { return Pull(position, time); });
            if (Hurt::Active()) Hurt::AtPoint(centre, Options::holeRadius.Float() * Options::hurtRadius.Float());
            if (phase == Phase::Pulling) {
                Show(kSmall + (kLarge - kSmall) * std::min(time * 2.0f / length, 1.0f) + 0.02f * std::sin(time * 12.0f));
                if (time >= length) Become(Phase::Crushing);
                return;
            }
            Show(std::max(kLarge * (1.0f - static_cast<float>(since / kCrushTime)), 0.06f));
            if (since < kCrushTime) return;
            Vanish();
            PlayEffect(kBurst, centre, Quaternion());
            Become(Phase::Blasting);
        }
    }

    void Tick() {
        if (phase == Phase::Off) return;
        try {
            Run();
        } catch (const std::exception& error) {
            Close();
            Runtime::Notify("Item Black Hole stopped", error.what());
        }
    }

    void Register() {
        Registry::AddButton(Category::kAbilities, kTitle, "Throws a black hole everyone can see. It pulls in loose items, crushes them and blasts them out", Throw)
                .supported = [] { return Loot::Supported() && Prefabs::CanDelete(); };
    }
}
