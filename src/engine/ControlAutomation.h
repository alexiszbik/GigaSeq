#pragma once

#include "Tick.h"

#include <cstdint>

struct ControlAutomation
{
    tick_t startTick = 0;
    tick_t endTick = 0;
    uint8_t controller = 0;
    uint8_t startValue = 0;
    uint8_t endValue = 0;
};
