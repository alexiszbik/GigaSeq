#include "HeaderView.h"

#include "HeaderText.h"
#include "ViewLayout.h"

#define CHAR_PLAY 16
#define CHAR_STOP 253

namespace GigaSeq
{
    using namespace ViewLayout;

    void HeaderView::drawSongName(const char *name)
    {
        drawHeaderText(*display_, 0, kHeaderRow1Y, kNameWidth, name);
    }

    void HeaderView::drawSequenceName(const char *name)
    {
        drawHeaderText(*display_, 0, kHeaderRow2Y, kNameWidth, name);
    }

    void HeaderView::drawPosition(uint16_t bar, uint8_t beat)
    {
        char text[16];
        char *p = appendUInt(text, bar);
        *p++ = '.';
        p = appendUInt(p, beat);
        *p = '\0';

        drawHeaderText(*display_, kPositionX, kHeaderRow1Y, kPositionWidth, text);
    }

    void HeaderView::drawBarCount(uint16_t barCount)
    {
        // ':' + up to 3 digits (barCount <= 255) + NUL
        char text[8];
        char *p = text;
        *p++ = ':';
        p = appendUInt(p, barCount);
        *p = '\0';

        drawHeaderText(*display_, kBarX, kHeaderRow1Y, kBarWidth, text);
    }

    void HeaderView::drawTransport(bool isPlaying)
    {
        drawHeaderChar(*display_, kTransportIconX, kHeaderRow1Y, kTransportIconWidth,
                       isPlaying ? CHAR_PLAY : CHAR_STOP);
    }

    void HeaderView::drawPending(const char *label)
    {
        const bool hasLabel = label && label[0] != '\0';
        drawHeaderText(*display_, kTransportIconX, kHeaderRow2Y, kPendingSwitchWidth, label, hasLabel);
    }

    void HeaderView::drawBpm(uint8_t bpm)
    {
        char text[8];
        char *p = appendUInt(text, bpm);
        *p = '\0';

        drawHeaderText(*display_, kBpmX, kHeaderRow2Y, kBpmWidth, text);
    }

} // namespace GigaSeq
