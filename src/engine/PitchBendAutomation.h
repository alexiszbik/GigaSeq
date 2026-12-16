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

inline uint8_t pitchBendAutomationValueAt(const PitchBendAutomation& automation, tick_t position) noexcept
{
    if (automation.startTick >= automation.endTick) {
        return automation.endValue;
    }

    const tick_t duration = automation.endTick - automation.startTick;
    const tick_t delta = position - automation.startTick;
    const int range = static_cast<int>(automation.endValue) - automation.startValue;

    return static_cast<uint16_t>(
        automation.startValue + range * static_cast<int>(delta) / static_cast<int>(duration));
}
