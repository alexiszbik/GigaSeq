#pragma once

#include "ActiveNotePool.h"
#include "AutomationList.h"
#include "ControlAutomation.h"
#include "ControlChange.h"
#include "PitchBend.h"
#include "PitchBendAutomation.h"
#include "midieffects/MidiEffect.h"
#include "MidiInOut.h"
#include "MuteEvent.h"
#include "Note.h"
#include "outmidirules/OutMidiRules.h"
#include "ProgramChange.h"
#include "TimedEventList.h"
#include "Tick.h"
#include "TrackPattern.h"

#include <cstdint>

using MuteChangedCallback = void (*)(uint8_t trackIndex, bool muted);

class SequenceTrack
{
public:
    SequenceTrack(const char* name = "", uint8_t channel = 0);

    const char* name() const noexcept { return name_; }
    uint8_t channel() const noexcept { return channel_; }

    void attachMidi(MidiInOut& midi);

    bool isMuted() const noexcept { return muted_; }
    void setMuted(bool muted);

    void setTrackIndex(uint8_t index);
    void setOnMuteChanged(MuteChangedCallback callback);

    void setStartMuted() { startMuted_ = true; }
    void setFill();

    bool getFill() { return isFill_; }

    void addNote(
        tick_t startTick,
        tick_t durationTicks,
        uint8_t note,
        uint8_t velocity);

    void addControlChange(const ControlChange& change);

    void addControlAutomation(
        tick_t startTick,
        tick_t endTick,
        uint8_t controller,
        uint8_t startValue,
        uint8_t endValue);

    void addProgramChange(const ProgramChange& change);
    void addMuteEvent(const MuteEvent& event);
    void addPitchBend(const PitchBend& pb);
    void addPitchBendAutomation(const PitchBendAutomation& automation);

    void setPattern(const TrackPattern& pattern, tick_t lengthInTicks, tick_t startInTicks);
    bool hasPattern() const noexcept { return pattern_ != nullptr; }

    void setPitchOffset(int offset) noexcept { pitchOffset_ = offset; }
    int pitchOffset() const noexcept { return pitchOffset_; }

    void setOutMidiRules(OutMidiRules* rules) noexcept { outMidiRules_ = rules; }
    void setMidiEffect(MidiEffect* effect) noexcept { midiEffect_ = effect; }

    void reset();
    void processTick(tick_t position, bool loopWrap);
    void releaseActiveNotes();

    // Set from the clock ISR when this track sends MIDI. Consumed on the main loop.
    bool takeMidiOutput(); //TODO ; rename this function to reflect its UI usage

private:
    void markMidiOutput();
    void startNote(const Note& note, tick_t durationTicks);
    void processPatternTick(tick_t position);
    void notifyMuteChanged();

    ActiveNotePool activeNotes_;

    const char* name_ = "";
    uint8_t channel_ = 0;
    uint8_t trackIndex_ = 0;

    bool muted_ = false;
    bool startMuted_ = false;
    bool isFill_ = false;
    bool hasPitchBends = false;
    volatile uint8_t midiOutputPending_ = 0;

    MidiInOut* midi_ = nullptr;
    OutMidiRules* outMidiRules_ = nullptr;
    MidiEffect* midiEffect_ = nullptr;
    MuteChangedCallback onMuteChanged_ = nullptr;

    const TrackPattern* pattern_ = nullptr;
    tick_t patternStart_ = 0;
    tick_t patternLength_ = 0;
    int pitchOffset_ = 0;

    TimedEventList<ScheduledNote> notes_;
    TimedEventList<ControlChange> controlChanges_;
    TimedEventList<ProgramChange> programChanges_;
    TimedEventList<PitchBend> pitchBends_;
    TimedEventList<MuteEvent> muteEvents_;

    AutomationList<ControlAutomation> controlAutomations_;
    AutomationList<PitchBendAutomation> pitchBendAutomations_;
};
