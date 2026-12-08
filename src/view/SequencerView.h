#pragma once

#include "GridCellView.h"
#include "HeaderView.h"
#include "KnobView.h"
#include "MyDisplay.h"
#include "OverlayView.h"
#include "SequencePool.h"
#include "TrackActivityView.h"
#include "ViewActionQueue.h"

#include <cstdint>

namespace GigaSeq
{
    // Facade of the screen. update*/drawTrack only enqueue actions (safe from
    // the clock ISR); processOne() draws one of them from the main loop.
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

        void showTrackActivity(uint8_t trackIndex, bool lightCell, unsigned long nowMs);
        void decayTrackActivity(unsigned long nowMs);
        void clearTrackActivity();

        void showTemporaryMessage(const char *text, uint32_t durationMs, unsigned long nowMs);
        bool updateOverlay(unsigned long nowMs);
        bool isOverlayActive() const { return overlay_.isActive(); }

        bool processOne();

    private:
        void enqueue(ViewActionType type, const char *text = nullptr);
        void execute(const ViewAction &action);

        MyDisplay *display_ = nullptr;
        ViewActionQueue queue_;

        HeaderView header_;
        KnobView knob_;
        GridCellView cells_;
        TrackActivityView activity_;
        OverlayView overlay_;
    };

} // namespace GigaSeq
