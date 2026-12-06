#pragma once

#include "MyDisplay.h"
#include "SequencePool.h"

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
    };

    class SequencerView
    {
    public:
        void begin(MyDisplay &display);
        void updateSequenceName(const char *name);
        void updateSongName(const char *name);
        void updatePosition(uint16_t bar, uint8_t beat);
        void updateSequenceInfos(uint16_t bar);
        void updateTransportState(bool isPlaying);
        void updatePending(PendingSwitch sw);
        void updateBpm(uint8_t bpm);
        void updateKnobValue(uint8_t knobIndex, uint16_t value);
        void redrawLastKnob();
        void drawTrack(uint8_t trackIndex, const char *text, bool state);

        void showTemporaryMessage(const char *text, uint32_t durationMs, unsigned long nowMs);
        bool updateOverlay(unsigned long nowMs);
        bool isOverlayActive() const { return overlayActive_; }

        bool processOne();

    private:
        void enqueueAction(const ViewAction &action);
        void copyActionText(char *dest, const char *src);

        void executeUpdateSequenceName(const char *name);
        void executeUpdateSongName(const char *name);
        void executeUpdatePosition(uint16_t bar, uint8_t beat);
        void executeDrawTrack(uint8_t trackIndex, const char *text, bool state);
        void executeUpdateSequenceInfos(uint16_t bar);
        void executeUpdateTransportState(bool isPlaying);
        void executePendingSwitch(const char* name);
        void executeUpdateBpm(uint8_t bpm);
        void executeUpdateKnobValue(uint8_t knobIndex, uint16_t value);
        void drawOverlay(const char *text);

        void drawHeaderText(int x, int y, int width, const char *text, bool inverted = false);
        void drawHeaderChar(int x, int y, int width, uint8_t ch);
        void prepareHeaderArea(int x, int y, int width, bool inverted = false);

        MyDisplay *display_ = nullptr;

        static constexpr int kWidth = 800;
        static constexpr int kHeight = 480;
        static constexpr int kTracksHeight = 380;
        static constexpr int kColCount = 4;
        static constexpr int kTrackCount = 16;

        static constexpr uint8_t kTrackTextSize = 3;
        static constexpr uint8_t kCharsPerLine = 10;

        static constexpr uint8_t kHeaderTextSize = 5;
        static constexpr int kHeaderCaracSize = 30;

        static constexpr int kHeaderHeight = 40;
        static constexpr int kSequencePosY = kHeaderHeight + 8;
        
        static constexpr int kSequenceNameWidth = 12 * kHeaderCaracSize;

        static constexpr int kTransportIconX = kWidth / 2;
        static constexpr int kPositionX = kTransportIconX + kHeaderCaracSize;

        static constexpr int kTransportIconWidth = kHeaderCaracSize;
        
        static constexpr int kPositionWidth = kHeaderCaracSize*6; //like 999.99;

        static constexpr int kBarWidth = kHeaderCaracSize*3;
        static constexpr int kBarX = kWidth - kBarWidth;
        
        static constexpr int kPendingSwitchWidth = kHeaderCaracSize*4;

        static constexpr int kBpmWidth = kHeaderCaracSize*3;
        static constexpr int kBpmX = kWidth - kBpmWidth;

        static constexpr uint8_t kKnobCount = 5;
        static constexpr int kKnobDisplayX = kTransportIconX + kPendingSwitchWidth;
        static constexpr int kKnobDisplayWidth = kBpmX - kKnobDisplayX;
        static constexpr int kKnobLetterWidth = kHeaderCaracSize;
        static constexpr int kKnobBarWidth = kKnobDisplayWidth - kKnobLetterWidth - 1;
        static constexpr uint16_t kKnobAdcMax = 1023;

        static constexpr uint8_t kQueueCapacity = 32;
        ViewAction queue_[kQueueCapacity];
        uint8_t queueHead_ = 0;
        uint8_t queueTail_ = 0;
        uint8_t queueCount_ = 0;

        unsigned long overlayUntilMs_ = 0;
        bool overlayActive_ = false;

        bool disable = false;

        bool lastKnobActive_ = false;
        uint8_t lastKnobIndex_ = 0;
        uint16_t lastKnobValue_ = 0;
    };

} // namespace GigaSeq
