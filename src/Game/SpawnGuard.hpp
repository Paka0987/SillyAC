#pragma once

#include <string>

namespace Silly::SpawnGuard {
    bool Blocked(const std::string& name);
    bool Begin(const std::string& name);
    void Tick();
    void Forgive();
}
