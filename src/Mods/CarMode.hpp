#pragma once

namespace Silly::CarMode {
    void Register();
    void Tick(bool newFrame);
    bool Driving();
    void ResetWheel();
    void ReloadSounds();
}
