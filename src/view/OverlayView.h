#pragma once

#include "MyDisplay.h"

#include <cstdint>

namespace GigaSeq
{
    // Centered message box shown for a limited time over the grid.
    class OverlayView
    {
    public:
        void begin(MyDisplay &display) { display_ = &display; }

        void show(const char *text, uint32_t durationMs, unsigned long nowMs);

        // Returns true once, when the overlay expires and the screen must be redrawn.
        bool update(unsigned long nowMs);
        bool isActive() const { return active_; }

    private:
        static constexpr int kWidth = 520;
        static constexpr int kHeight = 100;
        static constexpr uint8_t kTextSize = 3;
        static constexpr uint8_t kCharsPerLine = 24;

        MyDisplay *display_ = nullptr;
        unsigned long untilMs_ = 0;
        bool active_ = false;
    };

} // namespace GigaSeq
