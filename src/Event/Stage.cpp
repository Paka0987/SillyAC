#include "Stage.hpp"
#include "Core.hpp"
#include "Scene.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <string>

namespace Silly {
    using namespace Game;

    namespace {
        constexpr float kRadians = 0.01745329f;

        void SetShape(::SkinnedMeshRenderer* face, int shape, float weight) {
            static const EngineCall<void(int, float)> set("SkinnedMeshRenderer", "SetBlendShapeWeight");
            set(face, shape, weight);
        }
    }

    Stage::Stage(const std::filesystem::path& file) : bundle(file, "timeline") {}

    Stage::~Stage() {
        try {
            if (times) Light(0.0f, false, 0.0f);
            if (::GameObject* made = root.Get()) made->SetActive(false);
            root.Destroy();
        } catch (...) {
            Runtime::Notify("Event", "The scenery could not be cleared, restart the game");
        }
    }

    bool Stage::Load() {
        if (times) return true;
        if (!bundle.Load()) return false;
        Build();
        return true;
    }

    void Stage::Build() {
        auto next = std::make_unique<Timeline>(bundle.Words());
        ::GameObject* made = bundle.Make();
        root.Set(made);
        Bundle::Check(made);
        nodes = Children<::Transform>(made, ::Transform::GetType(), held);
        std::uint32_t names = Timeline::kNoNames;
        for (std::size_t i = 1; i < nodes.size(); ++i) {
            const std::string name = nodes[i]->GetName();
            names = Timeline::AddName(names, name);
            if (name.size() != 5 || !name.starts_with("floe")) continue;
            Floe& floe = floes[static_cast<std::size_t>(std::clamp(name[4] - '0', 0, kFloes - 1))];
            floe.place = nodes[i];
            floe.height = nodes[i]->GetLocalPosition().y;
            floe.object.Set(nodes[i]->GetGameObject());
            floe.on = floe.object.Get()->GetActiveSelf();
        }
        if (static_cast<int>(nodes.size()) != next->nodes || names != next->names) throw std::runtime_error("The event file is damaged");
        for (const Timeline::Span& span : next->spans) parts[span.node].spans.push_back(span);
        for (auto& [node, part] : parts) {
            part.object.Set(nodes[node]->GetGameObject());
            part.on = part.object.Get()->GetActiveSelf();
        }
        for (const Timeline::Track& track : next->tracks) {
            if (track.kind != Timeline::kShape || faces.contains(track.node)) continue;
            faces[track.node].Set(reinterpret_cast<::SkinnedMeshRenderer*>(nodes[track.node]->GetComponent(::SkinnedMeshRenderer::GetMonoType())));
        }
        times = std::move(next);
        Light(0.0f, false, 0.0f);
    }

    void Stage::Switch(Part& part, bool on) {
        ::GameObject* object = part.object.Get();
        if (part.on == on || !object) return;
        part.on = on;
        object->SetActive(on);
    }

    void Stage::Wake() { for (auto& [node, part] : parts) Switch(part, true); }

    void Stage::Pose(float time) {
        if (!root.Get()) throw std::runtime_error("The game removed the scenery");
        for (auto& [node, part] : parts) {
            Switch(part, std::any_of(part.spans.begin(), part.spans.end(), [time](const Timeline::Span& span) { return time >= span.from && time < span.to; }));
        }
        for (const Timeline::Track& track : times->tracks) {
            const auto [x, y, z, w] = times->Sample(track, time);
            if (track.kind == Timeline::kPlace) nodes[track.node]->SetLocalPosition({x, y, z});
            else if (track.kind == Timeline::kSize) nodes[track.node]->SetLocalScale({x, x, x});
            else if (track.kind == Timeline::kShape) SetShape(faces[track.node].Get(), track.slot, x);
            else nodes[track.node]->SetLocalRotation({x, y, z, w});
        }
    }

    void Stage::Place(Vector3 next, float yaw) {
        static const int id = Shaders::Id("_SillyStage");
        if (placed && next == centre && yaw == turn) return;
        placed = true;
        centre = next;
        turn = yaw;
        ::Transform* place = nodes[0];
        place->SetPosition(centre);
        place->SetRotation(Scene::Euler(0.0f, yaw, 0.0f));
        Shaders::Set(id, {std::sin(yaw * kRadians), std::cos(yaw * kRadians), centre.y, 0.0f});
    }

    void Stage::Float(int index, std::optional<Vector3> place) {
        constexpr float kStep = 0.012f;
        Floe& floe = floes[static_cast<std::size_t>(index)];
        ::GameObject* object = floe.object.Get();
        if (!object) return;
        if (floe.on != place.has_value()) {
            floe.on = place.has_value();
            object->SetActive(floe.on);
        }
        if (!place) return;
        const Vector3 away = *place - centre;
        const float sine = std::sin(turn * kRadians);
        const float cosine = std::cos(turn * kRadians);
        floe.place->SetLocalPosition({away.x * cosine - away.z * sine, floe.height - kStep * static_cast<float>(index), away.x * sine + away.z * cosine});
    }

    void Stage::Light(float time, bool visible, float flash) {
        static const int id = Shaders::Id("_SillyShow");
        Shaders::Set(id, {time, visible ? 1.0f : 0.0f, Scene::Linear() ? 1.0f : 0.0f, flash});
    }
}
