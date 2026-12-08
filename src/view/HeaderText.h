#pragma once

#include "MyDisplay.h"

#include <cstdint>

namespace GigaSeq
{
    // Clears a header slot (one header row high) and prints into it.
    void drawHeaderText(MyDisplay &display, int x, int y, int width, const char *text, bool inverted = false);
    void drawHeaderChar(MyDisplay &display, int x, int y, int width, uint8_t ch);

    // Writes value in decimal at p and returns the position after the last digit.
    char *appendUInt(char *p, uint32_t value);

} // namespace GigaSeq
