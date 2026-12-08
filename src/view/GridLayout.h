#pragma once

#include <cstdint>

namespace GigaSeq
{
    struct CellRect
    {
        int x = 0;
        int y = 0;
        int w = 0;
        int h = 0;
    };

    // Cell 0 is bottom-left, cells fill left to right then upwards.
    CellRect gridCellRect(uint8_t cellIndex);

} // namespace GigaSeq
