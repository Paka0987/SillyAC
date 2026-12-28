#pragma once

#include "Canvas.hpp"

#include <string>

namespace Silly::CarShape {
    struct Dial {
        int speed = 0;
        int gear = 0;
        bool miles = true;

        bool operator==(const Dial& other) const = default;
    };

    inline constexpr float kDialUp = 0.64f;
    inline constexpr float kDialBack = 0.5f;

    Canvas::Mesh Base(const Canvas::Colour& accent, float redline, bool gauge);
    Canvas::Mesh Readout(const Dial& dial, const Canvas::Colour& accent);
    Canvas::Mesh Needle();
    Canvas::Mesh Spokes(const Canvas::Colour& accent);
    Canvas::Mesh Ring();
    Canvas::Mesh Trim(const Canvas::Colour& accent);
    float NeedleTurn(float rpm, float redline);
}
