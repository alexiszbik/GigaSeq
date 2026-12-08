#include "GridLayout.h"

#include "ViewLayout.h"

namespace GigaSeq
{
    using namespace ViewLayout;

    CellRect gridCellRect(uint8_t cellIndex)
    {
        const int cellW = kWidth / kGridColCount;
        const int cellH = kGridHeight / kGridColCount;
        const uint8_t col = cellIndex % kGridColCount;
        const uint8_t row = kGridColCount - 1 - (cellIndex / kGridColCount);

        CellRect cell;
        cell.x = col * cellW;
        cell.y = kGridY + row * cellH;
        cell.w = cellW;
        cell.h = cellH;
        return cell;
    }

} // namespace GigaSeq
