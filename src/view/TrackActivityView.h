#pragma once

#include "MyDisplay.h"
#include "ViewLayout.h"

#include <cstdint>

namespace GigaSeq
{
    // Small square flashing in a grid cell corner when its track outputs MIDI.
    class TrackActivityView
    {
    public:
        void begin(MyDisplay &display) { display_ = &display; }

        void flash(uint8_t cellIndex, bool lightCell, unsigned long nowMs);
        void decay(unsigned long nowMs);
        void clear();

        // Re-paints a lit square after its cell background was redrawn.
        void restore(uint8_t cellIndex, bool lightCell);

    private:
        static constexpr int kSize = 8;
        static constexpr int kMargin = 12;
        static constexpr unsigned long kFlashMs = 100;

        struct Activity
        {
            bool lit = false;
            bool lightCell = false;
            unsigned long untilMs = 0;
        };

        void paint(uint8_t cellIndex, bool on, bool lightCell);

        MyDisplay *display_ = nullptr;
        Activity activity_[ViewLayout::kGridCellCount];
    };

} // namespace GigaSeq
