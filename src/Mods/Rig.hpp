#pragma once

#include <cstdint>

namespace Silly::Rig {
    bool Active();
    bool Sent(std::uint8_t* data);
    void Change(std::uint8_t* data);
    void Register();
}
