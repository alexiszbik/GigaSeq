#pragma once

#include "MyDisplay.h"

#include <cstdint>

namespace GigaSeq
{
    // Header text fields: names, transport, position, bar count, pending switch, BPM.
    class HeaderView
    {
    public:
        void begin(MyDisplay &display) { display_ = &display; }

        void drawSongName(const char *name);
        void drawSequenceName(const char *name);
        void drawPosition(uint16_t bar, uint8_t beat);
        void drawBarCount(uint16_t barCount);
        void drawTransport(bool isPlaying);
        void drawPending(const char *label);
        void drawBpm(uint8_t bpm);

    private:
        MyDisplay *display_ = nullptr;
    };

} // namespace GigaSeq
