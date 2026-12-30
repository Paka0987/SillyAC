#pragma once

#include <cstdint>

namespace Silly::CleanMic {
    void Register();
    bool On();
    void Clean(const void* source, float* data, int frames, int channels, int rate);
    void Clean(const void* source, std::int16_t* data, int frames, int channels, int rate);
}
