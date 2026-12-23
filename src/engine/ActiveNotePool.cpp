#include "ActiveNotePool.h"

namespace
{
    ActiveNotePool sharedPool;
}

ActiveNotePool& ActiveNotePool::shared()
{
    return sharedPool;
}

void ActiveNotePool::startNote(
    const void* owner,
    uint8_t channel,
    uint8_t note,
    uint8_t velocity,
    tick_t durationTicks,
    MidiInOut& midi)
{
    if (durationTicks == 0) {
        return;
    }

    midi.sendNoteOn(channel, note, velocity);

    if (activeNoteCount_ < kMaxActiveNotes) {
        activeNotes_[activeNoteCount_++] = { owner, channel, note, durationTicks };
    }
}

void ActiveNotePool::processTick(MidiInOut& midi)
{
    uint8_t write = 0;
    for (uint8_t read = 0; read < activeNoteCount_; ++read) {
        --activeNotes_[read].remainingTicks;

        if (activeNotes_[read].remainingTicks == 0) {
            midi.sendNoteOff(activeNotes_[read].channel, activeNotes_[read].note, 0);
        } else {
            activeNotes_[write++] = activeNotes_[read];
        }
    }
    activeNoteCount_ = write;
}

void ActiveNotePool::releaseAll(MidiInOut& midi)
{
    for (uint8_t i = 0; i < activeNoteCount_; ++i) {
        midi.sendNoteOff(activeNotes_[i].channel, activeNotes_[i].note, 0);
    }
    activeNoteCount_ = 0;
}

void ActiveNotePool::reset()
{
    activeNoteCount_ = 0;
}

void ActiveNotePool::releaseOwner(const void* owner, MidiInOut& midi)
{
    for (uint8_t i = 0; i < activeNoteCount_; ++i) {
        if (activeNotes_[i].owner == owner) {
            midi.sendNoteOff(activeNotes_[i].channel, activeNotes_[i].note, 0);
        }
    }
    resetOwner(owner);
}

void ActiveNotePool::resetOwner(const void* owner)
{
    uint8_t write = 0;
    for (uint8_t read = 0; read < activeNoteCount_; ++read) {
        if (activeNotes_[read].owner != owner) {
            activeNotes_[write++] = activeNotes_[read];
        }
    }
    activeNoteCount_ = write;
}
