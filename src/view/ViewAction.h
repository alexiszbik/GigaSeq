#pragma once

#include <cstdint>

namespace GigaSeq
{
    enum class ViewActionType : uint8_t
    {
        None,
        UpdateSongName,
        UpdateSequenceName,
        UpdatePosition,
        UpdateSequenceInfos,
        UpdateTransportState,
        DrawTrack,
        UpdatePending,
        UpdateBpm,
        UpdateKnobValue
    };

    struct ViewAction
    {
        ViewActionType type = ViewActionType::None;
        uint8_t trackIndex = 0;
        bool state = false;
        uint16_t value1 = 0;
        uint8_t value2 = 0;
        char text[31] = {0};

        void setText(const char *src);
    };

} // namespace GigaSeq
