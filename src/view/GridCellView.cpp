#include "GridCellView.h"

#include "GridLayout.h"
#include "TextBox.h"
#include "ViewLayout.h"

namespace GigaSeq
{
    using namespace ViewLayout;

    void GridCellView::draw(uint8_t cellIndex, const char *label, bool highlighted)
    {
        if (cellIndex >= kGridCellCount)
        {
            return;
        }

        // Explicit bg avoids Adafruit_GFX's default textbgcolor
        // (0xFFFF -> L8 index 255 -> wrong CLUT entry).
        display_->setTextColor(highlighted ? kBlack : kWhite,
                               highlighted ? kWhite : kBlack);

        const CellRect cell = gridCellRect(cellIndex);

        if (highlighted)
        {
            display_->fillRect(cell.x, cell.y, cell.w, cell.h, kWhite);
        }
        else
        {
            display_->fillRect(cell.x, cell.y, cell.w, cell.h, kBlack);
            display_->drawRect(cell.x, cell.y, cell.w, cell.h, kWhite);
        }

        if (label && label[0] != '\0')
        {
            printTextInRect(*display_, cell.x, cell.y, cell.w, cell.h, label, kTextSize, kCharsPerLine);
        }
    }

} // namespace GigaSeq
