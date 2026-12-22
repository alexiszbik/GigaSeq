#pragma once

#include "MidiInOut.h"

#include <cstddef>
#include <cstdint>

// One CC driven by a knob macro. min is the value sent with the knob fully
// counter-clockwise, max fully clockwise. min may be greater than max to
// invert the direction.
struct KnobMacroTarget {
    uint8_t channel;
    uint8_t controller;
    uint8_t min;
    uint8_t max;
};

// Maps a knob position to a list of CCs, each with its own range.
class KnobMacro {
public:
    static constexpr uint8_t kMaxTargets = 8;

    template <std::size_t N>
    explicit KnobMacro(const KnobMacroTarget (&targets)[N])
        : targets_(targets), count_(static_cast<uint8_t>(N)) {
        static_assert(N <= kMaxTargets, "Too many targets for a KnobMacro");
    }

    // knobValue is the raw knob value (0..1023). Only sends the CCs whose
    // value changed since the last call.
    void apply(uint16_t knobValue, MidiInOut& midi);

private:
    static constexpr uint8_t kNoValue = 0xFF;

    static uint8_t mapValue(const KnobMacroTarget& target, uint16_t knobValue);

    const KnobMacroTarget* targets_;
    uint8_t count_;
    uint8_t lastSent_[kMaxTargets] = {kNoValue, kNoValue, kNoValue, kNoValue,
                                      kNoValue, kNoValue, kNoValue, kNoValue};
};
