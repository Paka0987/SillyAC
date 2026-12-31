#include "MonsterGrab.hpp"

namespace Silly::MonsterGrab {
    void InstallHooks() {}
    bool Refuse(bool, void*) { return false; }
    bool StopsHit(const void*) { return false; }
    bool StopsPush() { return false; }
}
