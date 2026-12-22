#include "LoveriotLedRules.h"

#include "MidiChannel.h"
#include "MidiConst.h"
#include "LoveriotSamples.h"

LoveriotLedRules kLoveriotLedRules;

void LoveriotLedRules::processNoteOn(
    const Note& note,
    uint8_t channel,
    tick_t durationTicks,
    MidiInOut& midi)
{
    if (channel != MidiChannel::kSampler) {
        return;
    }

    switch (note.note) {
        //random led on snare
        case Loveriot::lrSnare:
            addNote(MidiChannel::kLedStrips, LedStrips::kWhiteLedsRandom.nextRandom(), note.velocity, durationTicks, midi);
            break;

        case Loveriot::lrClap:
            addNote(MidiChannel::kLedStrips, LedStrips::kWhite_ALL, note.velocity, durationTicks, midi);
            break;
        
        case Loveriot::lrStick:
            addNote(MidiChannel::kLedStrips, LedStrips::kRed_ALL, note.velocity, durationTicks, midi);
            break;
        default:
            break;
    }
}
