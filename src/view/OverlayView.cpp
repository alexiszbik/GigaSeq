#include "OverlayView.h"

#include "TextBox.h"
#include "ViewLayout.h"

namespace GigaSeq
{
    void OverlayView::show(const char *text, uint32_t durationMs, unsigned long nowMs)
    {
        if (!display_ || !text || durationMs == 0)
        {
            return;
        }

        untilMs_ = nowMs + durationMs;
        active_ = true;

        const int boxX = (ViewLayout::kWidth - kWidth) / 2;
        const int boxY = ViewLayout::kHeaderHeight + (ViewLayout::kGridHeight - kHeight) / 2;

        display_->fillRect(boxX, boxY, kWidth, kHeight, ViewLayout::kWhite);
        display_->drawRect(boxX, boxY, kWidth, kHeight, ViewLayout::kBlack);
        display_->setTextColor(ViewLayout::kBlack, ViewLayout::kWhite);
        printTextInRect(*display_, boxX, boxY, kWidth, kHeight, text, kTextSize, kCharsPerLine);
    }

    bool OverlayView::update(unsigned long nowMs)
    {
        if (!active_ || nowMs < untilMs_)
        {
            return false;
        }

        active_ = false;
        untilMs_ = 0;
        return true;
    }

} // namespace GigaSeq
