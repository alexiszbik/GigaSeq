#pragma once

#include "MidiInOut.h"
#include "Tick.h"

#include <cstdint>

struct ActiveNote
{
    const void* owner = nullptr; //Each note remember which SequenceTrack send it
    uint8_t channel = 0;
    uint8_t note = 0;
    tick_t remainingTicks = 0;
};

class ActiveNotePool
{
public:
    // Pool shared by all the tracks: only the playing sequence has sounding notes.
    static ActiveNotePool& shared();

    // owner: who started the note (a track), to release only its notes later.
    void startNote(
        const void* owner,
        uint8_t channel,
        uint8_t note,
        uint8_t velocity,
        tick_t durationTicks,
        MidiInOut& midi);

    void processTick(MidiInOut& midi);
    void releaseAll(MidiInOut& midi);
    void reset();

    // Same as releaseAll() and reset(), only for the notes of one owner.
    void releaseOwner(const void* owner, MidiInOut& midi);
    void resetOwner(const void* owner);

private:
    static constexpr uint8_t kMaxActiveNotes = 64;

    ActiveNote activeNotes_[kMaxActiveNotes];
    uint8_t activeNoteCount_ = 0;
};
