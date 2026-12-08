#pragma once

#include "MyDisplay.h"

#include <cstdint>

namespace GigaSeq
{
    // Header gauge showing the last touched knob (letter + horizontal bar).
    class KnobView
    {
    public:
        static constexpr uint8_t kKnobCount = 5;

        void begin(MyDisplay &display) { display_ = &display; }

        void draw(uint8_t knobIndex, uint16_t value);

        bool hasValue() const { return hasValue_; }
        uint8_t lastIndex() const { return lastIndex_; }
        uint16_t lastValue() const { return lastValue_; }

    private:
        static constexpr uint16_t kAdcMax = 1023;

        MyDisplay *display_ = nullptr;
        bool hasValue_ = false;
        uint8_t lastIndex_ = 0;
        uint16_t lastValue_ = 0;
    };

} // namespace GigaSeq
