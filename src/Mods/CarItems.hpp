#pragma once

#include "CarParts.hpp"
#include "Scene.hpp"

#include <cstdint>
#include <vector>

namespace Silly::CarItems {
    bool Supported();
    void Show(const CarParts::Plan& plan, const Scene::Pose& car, float degrees, float speed);
    void Remove();
    std::vector<std::uint32_t> Ids();
}
