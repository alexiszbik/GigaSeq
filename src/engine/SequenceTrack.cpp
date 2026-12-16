#include "SequenceTrack.h"

#include <algorithm>
#include <cstddef>
#include <stdexcept>

SequenceTrack::SequenceTrack(const char* name, uint8_t channel)
    : name_(name ? name : ""),
      channel_(channel)
{
}

void SequenceTrack::attachMidi(MidiInOut& midi)
{
    midi_ = &midi;
}

void SequenceTrack::addNote(
    tick_t startTick,
    tick_t durationTicks,
    uint8_t note,
    uint8_t velocity)
{
    if (durationTicks == 0) {
        return;
    }

    /*

    if (!fitsInTickRange(static_cast<uint32_t>(startTick) + durationTicks)) {
        throw std::invalid_argument("Note exceeds maximum tick range");
    }
    */

    notes_.add({ startTick, durationTicks, { note, velocity } });
}

void SequenceTrack::addControlChange(const ControlChange& change)
{
    controlChanges_.add(change);
}

void SequenceTrack::addControlAutomation(
    tick_t startTick,
    tick_t endTick,
    uint8_t controller,
    uint8_t startValue,
    uint8_t endValue)
{
    if (startTick > endTick) {
        return;
    }

    controlAutomations_.push_back({
        startTick,
        endTick,
        controller,
        startValue,
        endValue,
    });
    ccAutomationLastSent_.push_back(kAutomationNotSent);
}

void SequenceTrack::addProgramChange(const ProgramChange& change)
{
    programChanges_.add(change);
}

void SequenceTrack::addMuteEvent(const MuteEvent& event)
{
    muteEvents_.add(event);
}

void SequenceTrack::addPitchBend(const PitchBend& pb) 
{
    hasPitchBends = true;
    pitchBends_.add(pb);
}

void SequenceTrack::setPattern(const TrackPattern& pattern, tick_t lengthInTicks, tick_t startInTicks)
{
    pattern_ = &pattern;
    patternStart_ = startInTicks;
    patternLength_ = lengthInTicks;
}

void SequenceTrack::reset()
{
    notes_.reset();
    controlChanges_.reset();
    programChanges_.reset();
    muteEvents_.reset();
    std::fill(ccAutomationLastSent_.begin(), ccAutomationLastSent_.end(), kAutomationNotSent);
    activeNotes_.reset();
    pitchBends_.reset();
    midiOutputPending_ = 0;

    if (midiEffect_ != nullptr) {
        midiEffect_->reset();
    }

    const bool wasMuted = muted_;
    muted_ = startMuted_;
    if (muted_ != wasMuted) {
        notifyMuteChanged();
    }
}

void SequenceTrack::setTrackIndex(uint8_t index)
{
    trackIndex_ = index;
}

void SequenceTrack::setOnMuteChanged(MuteChangedCallback callback)
{
    onMuteChanged_ = callback;
}

void SequenceTrack::notifyMuteChanged()
{
    if (onMuteChanged_) {
        onMuteChanged_(trackIndex_, muted_);
    }
}

void SequenceTrack::markMidiOutput()
{
    midiOutputPending_ = 1;
}

bool SequenceTrack::takeMidiOutput()
{
    if (midiOutputPending_ == 0) {
        return false;
    }

    midiOutputPending_ = 0;
    return true;
}

void SequenceTrack::setFill() {
    isFill_ = true; 
    setStartMuted();
}

void SequenceTrack::setMuted(bool muted)
{
    if (muted == muted_) {
        return;
    }

    muted_ = muted;

    if (muted) {
        releaseActiveNotes();

        if (midiEffect_ != nullptr) {
            midiEffect_->reset();
        }

        notes_.reset();
        controlChanges_.reset();
        programChanges_.reset();
        muteEvents_.reset();
        pitchBends_.reset();
        std::fill(ccAutomationLastSent_.begin(), ccAutomationLastSent_.end(), kAutomationNotSent);
    }

    notifyMuteChanged();
}

void SequenceTrack::startNote(const Note& note, tick_t durationTicks)
{
    if (midi_ == nullptr) {
        return;
    }

    const uint8_t pitch = static_cast<uint8_t>(
        pitchOffset_ + static_cast<int>(note.note));

    activeNotes_.startNote(
        channel_,
        pitch,
        note.velocity,
        durationTicks,
        *midi_);

    if (outMidiRules_ != nullptr) {
        outMidiRules_->processNoteOn(
            { pitch, note.velocity },
            channel_,
            durationTicks,
            *midi_);
    }

    if (durationTicks > 0) {
        markMidiOutput();
    }
}

void SequenceTrack::releaseActiveNotes()
{
    if (midi_ != nullptr) {
        activeNotes_.releaseAll(*midi_);
    } else {
        activeNotes_.reset();
    }
}

void SequenceTrack::processPatternTick(tick_t position)
{
    if (!pattern_ || muted_ || pattern_->stepCount == 0) {
        return;
    }

    const tick_t stepDuration = patternStepDuration(*pattern_);
    if (stepDuration == 0) {
        return;
    }

    const tick_t local = position - patternStart_;
    if (local < 0 || local >= patternLength_) {
        return;
    }

    const uint8_t groove = patternEffectiveGroove(pattern_->rate, pattern_->groove);

    auto playStepAt = [&](uint16_t stepIndex) {
        const PatternStep& step = pattern_->steps[stepIndex];

        if (step.notes[0] == 0) {
            return;
        }

        //I added - 1 here to correct voice overlap
        //But what would be awesome would be the ability to have durationMul under 1
        const tick_t noteDuration = stepDuration * step.durationMul - 1;
        for (uint8_t i = 0; i < kMaxNotesPerPatternStep && step.notes[i] != 0; ++i) {
            const Note note = {
                static_cast<uint8_t>(pitchOffset_ + static_cast<int>(step.notes[i])),
                step.velocity,
            };

            if (midiEffect_ != nullptr) {
                midiEffect_->onSourceNote(note, noteDuration, local);
            } else {
                startNote({ step.notes[i], step.velocity }, noteDuration);
            }
        }
    };

    if (groove == 0) {
        if (local % stepDuration != 0) {
            return;
        }

        playStepAt(static_cast<uint16_t>((local / stepDuration) % pattern_->stepCount));
        return;
    }

    const tick_t offBeatDelay = patternStepGrooveOffset(stepDuration, groove);

    if (local % stepDuration == 0) { 
        const uint16_t stepIndex = static_cast<uint16_t>((local / stepDuration) % pattern_->stepCount);

        if ((stepIndex & 1u) == 0u) { //not off beat
            playStepAt(stepIndex);
        }
    }

    if (local >= offBeatDelay) {
        const tick_t adjustedLocal = local - offBeatDelay;

        if (adjustedLocal % stepDuration == 0) {
            const uint16_t stepIndex = static_cast<uint16_t>(
                (adjustedLocal / stepDuration) % pattern_->stepCount);

            if ((stepIndex & 1u) != 0u) { //off beat
                playStepAt(stepIndex);
            }
        }
    }
}

void SequenceTrack::processControlAutomations(tick_t position, bool loopWrap)
{
    if (controlAutomations_.empty()) {
        return;
    }

    if (loopWrap) {
        std::fill(ccAutomationLastSent_.begin(), ccAutomationLastSent_.end(), kAutomationNotSent);
    }

    for (std::size_t i = 0; i < controlAutomations_.size(); ++i) {
        const ControlAutomation& automation = controlAutomations_[i];

        if (position < automation.startTick || position > automation.endTick) {
            continue;
        }

        const uint8_t value = automationValueAt(automation, position);
        if (ccAutomationLastSent_[i] == value) {
            continue;
        }

        midi_->sendControlChange(channel_, automation.controller, value);
        ccAutomationLastSent_[i] = value;
        markMidiOutput();
    }
}

void SequenceTrack::processTick(tick_t position, bool loopWrap)
{
    // we will just mute the notes, control changes & program changes will not be affected
    // is this really what we want ?

    programChanges_.process(position, loopWrap, [this](const ProgramChange& change) {
        midi_->sendProgramChange(channel_, change.program);
        markMidiOutput();
    });

    controlChanges_.process(position, loopWrap, [this](const ControlChange& change) {
        midi_->sendControlChange(channel_, change.controller, change.value);
        markMidiOutput();
    });

    processControlAutomations(position, loopWrap);

    muteEvents_.process(position, loopWrap, [this](const MuteEvent& e) {
        setMuted(e.mute);
    });

    if (!hasPitchBends) {
        if (position == 0) {
            midi_->sendPitchBend(channel_, 8192);
        }
    } else { 
        pitchBends_.process(position, loopWrap, [this](const PitchBend& e) {
            midi_->sendPitchBend(channel_, e.value);
            markMidiOutput();
        });
    }



    notes_.process(position, loopWrap, [this](const ScheduledNote& scheduledNote) {
        if (!muted_) {
            startNote(scheduledNote.note, scheduledNote.durationTicks);
        }
    });

    if (loopWrap && midiEffect_ != nullptr) {
        midiEffect_->reset();
    }

    processPatternTick(position);

    if (midiEffect_ != nullptr && midi_ != nullptr && !muted_ && pattern_) {
        const tick_t local = position - patternStart_;
        if (local >= 0 && local < patternLength_
            && midiEffect_->processTick(local, channel_, activeNotes_, *midi_)) {
            markMidiOutput();
        }
    }

    if (midi_ != nullptr) {
        activeNotes_.processTick(*midi_);
    }
}
