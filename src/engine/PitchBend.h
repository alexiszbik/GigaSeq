#pragma once

#include "Tick.h"

#include <cstdint>

#define PB_HALF 8192
#define PB_MAX 16383

struct PitchBend
{
    tick_t tick = 0;
    uint16_t value = PB_HALF; //coded value on 14 bits, middle is 8192, min is 0, max is 16383
};

// Converts a bend from -1.0 (full down) to 1.0 (full up) to its 14 bits value, 0.0 is the exact middle.
inline uint16_t pitchBendValue(double bend) noexcept
{
    if (bend <= -1.0) {
        return 0;
    }
    if (bend >= 1.0) {
        return PB_MAX;
    }

    const double scale = bend < 0.0 ? PB_HALF : PB_MAX - PB_HALF;
    return static_cast<uint16_t>(PB_HALF + bend * scale + 0.5);
}
