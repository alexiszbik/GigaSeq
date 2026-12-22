#include "KnobMacro.h"

namespace {

constexpr uint16_t kAdcMax = 1023;

// Dead zone at both ends of the travel. The knob filter and its change
// threshold stop a little short of 0 and 1023, so without it min and max
// would never be reached.
constexpr uint16_t kEdge = 24;
constexpr uint16_t kSpan = kAdcMax - 2 * kEdge;

}  // namespace

void KnobMacro::apply(uint16_t knobValue, MidiInOut& midi) {
    for (uint8_t i = 0; i < count_; ++i) {
        const KnobMacroTarget& target = targets_[i];
        const uint8_t value = mapValue(target, knobValue);
        if (value == lastSent_[i]) {
            continue;
        }
        lastSent_[i] = value;
        midi.sendControlChange(target.channel, target.controller, value);
    }
}

uint8_t KnobMacro::mapValue(const KnobMacroTarget& target, uint16_t knobValue) {
    uint16_t position = knobValue > kEdge ? knobValue - kEdge : 0;
    if (position > kSpan) {
        position = kSpan;
    }

    const bool inverted = target.min > target.max;
    const uint8_t range = inverted ? target.min - target.max : target.max - target.min;
    const uint8_t offset =
        static_cast<uint8_t>((static_cast<uint32_t>(range) * position + kSpan / 2) / kSpan);

    return inverted ? target.min - offset : target.min + offset;
}
