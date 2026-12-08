#include "SequencerView.h"

#include "ViewLayout.h"

namespace GigaSeq
{
    namespace
    {
        const char *pendingLabel(PendingSwitch sw)
        {
            switch (sw)
            {
                case PendingSwitch::Next: return "NEXT";
                case PendingSwitch::Previous: return "PREV";
                case PendingSwitch::JumpToSong: return "SONG";
                default: return "";
            }
        }
    }

    void SequencerView::begin(MyDisplay &display)
    {
        display_ = &display;
        display_->fillScreen(ViewLayout::kBlack);
        display_->setTextColor(ViewLayout::kWhite, ViewLayout::kBlack);

        header_.begin(display);
        knob_.begin(display);
        cells_.begin(display);
        activity_.begin(display);
        overlay_.begin(display);
    }

    void SequencerView::enqueue(ViewActionType type, const char *text)
    {
        ViewAction action;
        action.type = type;
        action.setText(text);
        queue_.push(action);
    }

    void SequencerView::updateSequenceName(const char *name)
    {
        enqueue(ViewActionType::UpdateSequenceName, name);
    }

    void SequencerView::updateSongName(const char *name)
    {
        enqueue(ViewActionType::UpdateSongName, name);
    }

    void SequencerView::updatePending(PendingSwitch sw)
    {
        enqueue(ViewActionType::UpdatePending, pendingLabel(sw));
    }

    void SequencerView::updateSequenceInfos(uint16_t bar)
    {
        ViewAction action;
        action.type = ViewActionType::UpdateSequenceInfos;
        action.value1 = bar;
        queue_.push(action);
    }

    void SequencerView::updatePosition(uint16_t bar, uint8_t beat)
    {
        ViewAction action;
        action.type = ViewActionType::UpdatePosition;
        action.value1 = bar;
        action.value2 = beat;
        queue_.push(action);
    }

    void SequencerView::updateTransportState(bool isPlaying)
    {
        ViewAction action;
        action.type = ViewActionType::UpdateTransportState;
        action.state = isPlaying;
        queue_.push(action);
    }

    void SequencerView::updateBpm(uint8_t bpm)
    {
        ViewAction action;
        action.type = ViewActionType::UpdateBpm;
        action.value2 = bpm;
        queue_.push(action);
    }

    void SequencerView::updateKnobValue(uint8_t knobIndex, uint16_t value)
    {
        ViewAction action;
        action.type = ViewActionType::UpdateKnobValue;
        action.value1 = value;
        action.value2 = knobIndex;
        queue_.push(action);
    }

    void SequencerView::redrawLastKnob()
    {
        if (knob_.hasValue())
        {
            updateKnobValue(knob_.lastIndex(), knob_.lastValue());
        }
    }

    void SequencerView::drawTrack(uint8_t trackIndex, const char *text, bool state)
    {
        if (trackIndex >= ViewLayout::kGridCellCount)
        {
            return;
        }

        ViewAction action;
        action.type = ViewActionType::DrawTrack;
        action.trackIndex = trackIndex;
        action.state = state;
        action.setText(text);
        queue_.push(action);
    }

    void SequencerView::showTrackActivity(uint8_t trackIndex, bool lightCell, unsigned long nowMs)
    {
        if (display_)
        {
            activity_.flash(trackIndex, lightCell, nowMs);
        }
    }

    void SequencerView::decayTrackActivity(unsigned long nowMs)
    {
        if (display_)
        {
            activity_.decay(nowMs);
        }
    }

    void SequencerView::clearTrackActivity()
    {
        activity_.clear();
    }

    void SequencerView::showTemporaryMessage(const char *text, uint32_t durationMs, unsigned long nowMs)
    {
        overlay_.show(text, durationMs, nowMs);
    }

    bool SequencerView::updateOverlay(unsigned long nowMs)
    {
        return overlay_.update(nowMs);
    }

    bool SequencerView::processOne()
    {
        ViewAction action;
        if (!queue_.pop(action))
        {
            return false;
        }

        if (display_)
        {
            execute(action);
        }
        return true;
    }

    void SequencerView::execute(const ViewAction &action)
    {
        switch (action.type)
        {
            case ViewActionType::UpdateSongName:
                header_.drawSongName(action.text);
                break;
            case ViewActionType::UpdateSequenceName:
                header_.drawSequenceName(action.text);
                break;
            case ViewActionType::UpdatePosition:
                header_.drawPosition(action.value1, action.value2);
                break;
            case ViewActionType::UpdateSequenceInfos:
                header_.drawBarCount(action.value1);
                break;
            case ViewActionType::UpdateTransportState:
                header_.drawTransport(action.state);
                break;
            case ViewActionType::UpdatePending:
                header_.drawPending(action.text);
                break;
            case ViewActionType::UpdateBpm:
                header_.drawBpm(action.value2);
                break;
            case ViewActionType::UpdateKnobValue:
                knob_.draw(action.value2, action.value1);
                break;
            case ViewActionType::DrawTrack:
                cells_.draw(action.trackIndex, action.text, action.state);
                activity_.restore(action.trackIndex, action.state);
                break;
            default:
                break;
        }
    }

} // namespace GigaSeq
