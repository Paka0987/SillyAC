#pragma once

#include "Game.hpp"

#include <cstddef>

namespace Silly::ItemLock {
    void Share(::Component* object);
    void Update(std::size_t others);
    void Register();
    void Tick();
}
