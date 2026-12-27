#pragma once

namespace Silly::HandMenu {
    struct Buttons {
        bool menu = false;
        bool menuGrip = false;
    };

    void Tick(const Buttons& buttons);
    void Close();
    bool IsOpen();
}
