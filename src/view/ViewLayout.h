#pragma once

#include <cstdint>

namespace GigaSeq
{
    namespace ViewLayout
    {
        constexpr uint8_t kBlack = 0;
        constexpr uint8_t kWhite = 1;

        constexpr int kWidth = 800;
        constexpr int kHeight = 480;

        // Header: two text rows of kHeaderHeight.
        constexpr uint8_t kHeaderTextSize = 5;
        constexpr int kHeaderCharSize = 30;
        constexpr int kHeaderHeight = 40;
        constexpr int kHeaderRow1Y = 0;
        constexpr int kHeaderRow2Y = kHeaderHeight + 8;

        constexpr int kNameWidth = 12 * kHeaderCharSize;

        constexpr int kTransportIconX = kWidth / 2;
        constexpr int kTransportIconWidth = kHeaderCharSize;

        constexpr int kPositionX = kTransportIconX + kHeaderCharSize;
        constexpr int kPositionWidth = kHeaderCharSize * 6; // like 999.99

        constexpr int kBarWidth = kHeaderCharSize * 3;
        constexpr int kBarX = kWidth - kBarWidth;

        constexpr int kPendingSwitchWidth = kHeaderCharSize * 4;

        constexpr int kBpmWidth = kHeaderCharSize * 3;
        constexpr int kBpmX = kWidth - kBpmWidth;

        constexpr int kKnobX = kTransportIconX + kPendingSwitchWidth;
        constexpr int kKnobWidth = kBpmX - kKnobX;

        // Track grid: 4x4 cells below the header.
        constexpr int kGridHeight = 380;
        constexpr int kGridY = kHeight - kGridHeight;
        constexpr int kGridColCount = 4;
        constexpr int kGridCellCount = 16;
    } // namespace ViewLayout
} // namespace GigaSeq
