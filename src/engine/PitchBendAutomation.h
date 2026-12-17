#pragma once

#include "Tick.h"
#include "PitchBend.h"

#include <cstdint>

struct PitchBendAutomation
{
    tick_t startTick = 0;
    tick_t endTick = 0;
    uint16_t startValue = PB_HALF;
    uint16_t endValue = PB_HALF;
};
