#include "LoveriotSequenceFactory.h"

#include "factories/SequenceBuilder.h"
#include "factories/SequenceTrackFactory.h"
#include "factories/loveriot/LoveriotTrackFactory.h"
#include "MidiConst.h"

namespace {
constexpr uint8_t songTempo = 130;
}

Sequence LoveriotSequenceFactory::loveriotIntro()
{
    Sequence seq = buildSequence(
        8, 4, 0, "Intro", songTempo, true,
        {
            SequenceTrackFactory::kickFour,
            LoveriotTrackFactory::loveriotStrng,
            track(LoveriotTrackFactory::loveriotCutted).muted(),
            track(LoveriotTrackFactory::loveriotHatLoop).muted(),
            track(LoveriotTrackFactory::loveriotRimStick).muted(),
            track(LoveriotTrackFactory::loveriotClap).muted(),
            track(LoveriotTrackFactory::loveriotModSeq).muted(),
            track(LoveriotTrackFactory::loveriotBass).muted(),
            track(LoveriotTrackFactory::loveriotRiz).asFill().withMuteEvent(TICK(0)),
            track(SequenceTrackFactory::polySynth)
                .withProgramChange(PolySynth::kLoveRiotPluck),
        });
    return seq;
}

Sequence LoveriotSequenceFactory::loveriotFirstDrop()
{
    Sequence seq = buildSequence(
        16, 4, 0, "First Drop", songTempo, false,
        {
            track(LoveriotTrackFactory::loveriotStrng).withStart(TICK(8)),
            LoveriotTrackFactory::loveriotModSeq,
            LoveriotTrackFactory::loveriotBass,
            LoveriotTrackFactory::loveriotDuhVoice,
            LoveriotTrackFactory::loveriotSynth,
            LoveriotTrackFactory::loveriotFirstDropEvents,
        });
    return seq;
}


Sequence LoveriotSequenceFactory::loveriotClimaxA()
{
    tick_t len = TICK(15,3);
    Sequence seq = buildSequence(
        16, 4, 0, "ClimaxA", songTempo, false,
        {
            SequenceTrackFactory::kickFour,
            LoveriotTrackFactory::loveriotStrng,
            LoveriotTrackFactory::loveriotCutted,
            LoveriotTrackFactory::loveriotHatLoop,
            track(LoveriotTrackFactory::loveriotRimStick).withLength(len),
            LoveriotTrackFactory::loveriotClap,
            LoveriotTrackFactory::loveriotModSeq,
            track(LoveriotTrackFactory::loveriotBass).withLength(len),
            track(LoveriotTrackFactory::loveriotDuhVoice).withLength(len),
            LoveriotTrackFactory::loveriotSynth,
            LoveriotTrackFactory::loveriotHuhVoice,
            track(SequenceTrackFactory::modularA).withCC(ModularA::kGlobalMute_cc, ON, len)
        });
    return seq;
}

Sequence LoveriotSequenceFactory::loveriotDiscoPart()
{
    Sequence seq = buildSequence(
        16, 4, 8, "DiscoPart", songTempo, true,
        {
            SequenceTrackFactory::kickFour,
            LoveriotTrackFactory::loveriotStrng,
            LoveriotTrackFactory::loveriotHatLoop,
            LoveriotTrackFactory::loveriotRimStick,
            LoveriotTrackFactory::loveriotBass,
            LoveriotTrackFactory::loveriotDuhVoiceB,
            LoveriotTrackFactory::loveriotDoorSlam,
            track(LoveriotTrackFactory::loveriotRiz).asFill().withMuteEvent(TICK(8)),
            track(LoveriotTrackFactory::loveriotDisco).muted(),
            track(LoveriotTrackFactory::loveriotClap).muted(),
            track(LoveriotTrackFactory::loveriotDiscoDrum).muted(),
            track(LoveriotTrackFactory::loveriotTriangle).muted(),
            track(LoveriotTrackFactory::loveriotModSeq).muted(),
            track(LoveriotTrackFactory::loveriotCyril).muted(),
            track(LoveriotTrackFactory::loveriotSynth).muted(),
            track(SequenceTrackFactory::modularA).withCC(ModularA::kGlobalMute_cc, OFF)
        });
    return seq;
}

Sequence LoveriotSequenceFactory::loveriotFinalDrop()
{
    tick_t dropTime = TICK(15,2);
    Sequence seq = buildSequence(
        16, 4, 0, "FinalDrop", songTempo, false,
        {
            track(LoveriotTrackFactory::loveriotSynthBreak).withLength(dropTime),
            track(SequenceTrackFactory::modularA)
                .withCC(ModularA::kGlobalMute_cc, ON)
                .withCC(ModularA::kGlobalMute_cc, OFF, TICK(8)),
            track(LoveriotTrackFactory::loveriotModSeq).withStart(TICK(8)),
            LoveriotTrackFactory::loveriotDisco,
            LoveriotTrackFactory::loveriotSnareRoll,
        });
    return seq;
}

Sequence LoveriotSequenceFactory::loveriotClimaxB()
{
    Sequence seq = buildSequence(
        8, 4, 0, "ClimaxB", songTempo, true,
        {
            SequenceTrackFactory::kickFour,
            LoveriotTrackFactory::loveriotStrng,
            LoveriotTrackFactory::loveriotHatLoop,
            LoveriotTrackFactory::loveriotRimStick,
            LoveriotTrackFactory::loveriotCutted,
            LoveriotTrackFactory::loveriotClap,
            LoveriotTrackFactory::loveriotBass,
            LoveriotTrackFactory::loveriotModSeq,
            LoveriotTrackFactory::loveriotDiscoDrum,
            LoveriotTrackFactory::loveriotDisco,

        });
    return seq;
}

Sequence LoveriotSequenceFactory::loveriotEnd()
{
    Sequence seq = buildSequence(
        8, 4, 0, "End", songTempo, true,
        {
            SequenceTrackFactory::kickFour,
        });
    return seq;
}

Sequence LoveriotSequenceFactory::loveriotFull()
{
    Sequence seq = buildSequence(
        8, 4, 0, "Full", songTempo, true,
        {
            SequenceTrackFactory::kickFour,
            LoveriotTrackFactory::loveriotStrng,
            track(LoveriotTrackFactory::loveriotCutted).muted(),
            LoveriotTrackFactory::loveriotHatLoop,
            LoveriotTrackFactory::loveriotRimStick,
            LoveriotTrackFactory::loveriotClap,
            LoveriotTrackFactory::loveriotModSeq,
            LoveriotTrackFactory::loveriotDuhVoice,
            LoveriotTrackFactory::loveriotSynth,
            LoveriotTrackFactory::loveriotBass,
            track(LoveriotTrackFactory::loveriotDisco).muted(),
            track(LoveriotTrackFactory::loveriotDiscoDrum).muted(),
            track(LoveriotTrackFactory::loveriotTriangle).muted(),
            track(LoveriotTrackFactory::loveriotCyril).muted(),
            track(SequenceTrackFactory::polySynth)
                .withProgramChange(PolySynth::kLoveRiotPluck),
        });
    return seq;
}

