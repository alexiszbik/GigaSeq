#pragma once

#include "MyDisplay.h"

#include <cstdint>

namespace GigaSeq
{
    // Draws one labelled cell of the 4x4 grid (track or song).
    class GridCellView
    {
    public:
        void begin(MyDisplay &display) { display_ = &display; }

        // highlighted: white cell with black text, otherwise outlined black cell.
        void draw(uint8_t cellIndex, const char *label, bool highlighted);

    private:
        static constexpr uint8_t kTextSize = 3;
        static constexpr uint8_t kCharsPerLine = 10;

        MyDisplay *display_ = nullptr;
    };

} // namespace GigaSeq
