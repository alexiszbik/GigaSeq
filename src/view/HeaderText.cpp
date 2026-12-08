#include "HeaderText.h"

#include "ViewLayout.h"

namespace GigaSeq
{
    using namespace ViewLayout;

    namespace
    {
        void prepareHeaderArea(MyDisplay &display, int x, int y, int width, bool inverted)
        {
            const uint8_t bg = inverted ? kWhite : kBlack;
            const uint8_t fg = inverted ? kBlack : kWhite;
            display.fillRect(x, y, width, kHeaderHeight, bg);
            display.setTextSize(kHeaderTextSize);
            display.setTextColor(fg, bg);
            display.setCursor(x, y);
        }
    }

    void drawHeaderText(MyDisplay &display, int x, int y, int width, const char *text, bool inverted)
    {
        prepareHeaderArea(display, x, y, width, inverted);
        if (text)
        {
            display.print(text);
        }
    }

    void drawHeaderChar(MyDisplay &display, int x, int y, int width, uint8_t ch)
    {
        prepareHeaderArea(display, x, y, width, false);
        display.write(ch);
    }

    char *appendUInt(char *p, uint32_t value)
    {
        if (value == 0)
        {
            *p++ = '0';
            return p;
        }
        char tmp[10];
        int i = 0;
        while (value > 0)
        {
            tmp[i++] = '0' + (value % 10);
            value /= 10;
        }
        while (i > 0)
        {
            *p++ = tmp[--i];
        }
        return p;
    }

} // namespace GigaSeq
