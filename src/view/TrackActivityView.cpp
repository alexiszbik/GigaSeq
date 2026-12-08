#include "TrackActivityView.h"

#include "GridLayout.h"

namespace GigaSeq
{
    using namespace ViewLayout;

    void TrackActivityView::paint(uint8_t cellIndex, bool on, bool lightCell)
    {
        // The square contrasts with the cell background when on, matches it when off.
        const uint8_t color = (on != lightCell) ? kWhite : kBlack;
        const CellRect cell = gridCellRect(cellIndex);
        const int x = cell.x + cell.w - kMargin - kSize;
        const int y = cell.y + cell.h - kMargin - kSize;
        display_->fillRectUrgent(x, y, kSize, kSize, color);
    }

    void TrackActivityView::flash(uint8_t cellIndex, bool lightCell, unsigned long nowMs)
    {
        if (cellIndex >= kGridCellCount)
        {
            return;
        }

        Activity &activity = activity_[cellIndex];
        const bool sameLook = activity.lit && activity.lightCell == lightCell;
        activity.lightCell = lightCell;
        activity.untilMs = nowMs + kFlashMs;
        if (sameLook)
        {
            return;
        }

        activity.lit = true;
        paint(cellIndex, true, lightCell);
    }

    void TrackActivityView::decay(unsigned long nowMs)
    {
        for (uint8_t cellIndex = 0; cellIndex < kGridCellCount; ++cellIndex)
        {
            Activity &activity = activity_[cellIndex];
            if (!activity.lit || nowMs < activity.untilMs)
            {
                continue;
            }

            paint(cellIndex, false, activity.lightCell);
            activity.lit = false;
        }
    }

    void TrackActivityView::clear()
    {
        for (Activity &activity : activity_)
        {
            activity.lit = false;
            activity.untilMs = 0;
        }
    }

    void TrackActivityView::restore(uint8_t cellIndex, bool lightCell)
    {
        if (cellIndex >= kGridCellCount)
        {
            return;
        }

        Activity &activity = activity_[cellIndex];
        if (!activity.lit)
        {
            return;
        }

        activity.lightCell = lightCell;
        paint(cellIndex, true, lightCell);
    }

} // namespace GigaSeq
