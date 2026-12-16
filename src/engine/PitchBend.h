#pragma once

#include "Tick.h"

#include <cstdint>

#define PB_HALF 8192

struct PitchBend
{
    tick_t tick = 0;
    uint16_t value = PB_HALF; //coded value on 14 bits, middle is 8192, min is 0, max is 16383
};