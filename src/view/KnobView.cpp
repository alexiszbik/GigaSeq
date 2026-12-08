#include "KnobView.h"

#include "HeaderText.h"
#include "ViewLayout.h"

namespace GigaSeq
{
    using namespace ViewLayout;

    namespace
    {
        constexpr int kLetterWidth = kHeaderCharSize;
        constexpr int kGaugeX = kKnobX + kLetterWidth;
        constexpr int kGaugeWidth = kKnobWidth - kLetterWidth - 1;
    }

    void KnobView::draw(uint8_t knobIndex, uint16_t value)
    {
        if (knobIndex >= kKnobCount)
        {
            return;
        }

        if (value > kAdcMax)
        {
            value = kAdcMax;
        }

        hasValue_ = true;
        lastIndex_ = knobIndex;
        lastValue_ = value;

        const char label[2] = {static_cast<char>('A' + knobIndex), '\0'};
        drawHeaderText(*display_, kKnobX, kHeaderRow2Y, kLetterWidth, label);

        const int innerBarW = kGaugeWidth - 2;
        const int fillW = static_cast<int>((static_cast<uint32_t>(innerBarW) * value) / kAdcMax);

        display_->fillRect(kGaugeX, kHeaderRow2Y, kGaugeWidth, kHeaderHeight, kBlack);
        display_->drawRect(kGaugeX, kHeaderRow2Y, kGaugeWidth, kHeaderHeight, kWhite);
        if (fillW > 0)
        {
            display_->fillRect(kGaugeX + 1, kHeaderRow2Y + 1, fillW, kHeaderHeight - 2, kWhite);
        }
    }

} // namespace GigaSeq
