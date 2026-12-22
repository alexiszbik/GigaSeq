#include "LoveriotSequenceFactory.h"

#include "factories/SequenceBuilder.h"
#include "factories/SequenceTrackFactory.h"
#include "factories/loveriot/LoveriotTrackFactory.h"
#include "factories/loveriot/LoveriotLedRules.h"
#include "factories/loveriot/LoveriotSamples.h"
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
            track(SequenceTrackFactory::matrix).withProgramChange(LedMatrix::kLoveriot_hearth),
            track(SequenceTrackFactory::ledStrips).withCC(LedStrips::kDecay_cc, 20),
            track(SequenceTrackFactory::drumMachine)
                .withCC(DrumMachine::kPerformMode_cc, OFF)
                .withNote(Loveriot::lrBongohi),
            
        });
    addOutMidiRules(seq, &kLoveriotLedRules);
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
            LoveriotTrackFactory::loveriotRiz,
            track(LoveriotTrackFactory::loveriotClap).withStart(TICK(8)),
        });
    addOutMidiRules(seq, &kLoveriotLedRules);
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
    addOutMidiRules(seq, &kLoveriotLedRules);
    return seq;
}

Sequence LoveriotSequenceFactory::loveriotDiscoPart()
{
    Sequence seq = buildSequence(
        16, 4, 8, "DiscoPart", songTempo, true,
        {
            SequenceTrackFactory::kickFour,
            LoveriotTrackFactory::loveriotStrngNoFx,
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
    addOutMidiRules(seq, &kLoveriotLedRules);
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
                .withCC(ModularA::kGlobalMute_cc, ON, 0)
                .withCC(ModularA::kGlobalMute_cc, OFF, TICK(8))
                .withCC(ModularA::kGlobalMute_cc, ON, TICK(15,2)),
            track(SequenceTrackFactory::polySynth)
                .withCC(PolySynth::kGlobalMute_cc, ON, TICK(15,2))
                .withAutomation(0, dropTime, PolySynth::kFilterEnv_cc, 40, 127)
                .withAutomation(0, dropTime, PolySynth::kFilterCutoff_cc, 40, 127),
            track(LoveriotTrackFactory::loveriotModSeq).withStart(TICK(8)),
            LoveriotTrackFactory::loveriotDisco,
            LoveriotTrackFactory::loveriotSnareRoll,
            LoveriotTrackFactory::loveriotDropEvents,
            track(SequenceTrackFactory::drumMachine)
                .withCC(DrumMachine::kMuteAll_cc, ON),
            track(SequenceTrackFactory::microfreak).withProgramChange(Microfreak::kLoveRiot)
        });
    addOutMidiRules(seq, &kLoveriotLedRules);
    return seq;
}

Sequence LoveriotSequenceFactory::loveriotClimaxB()
{
    Sequence seq = buildSequence(
        16, 4, 8, "ClimaxB", songTempo, true,
        {
            SequenceTrackFactory::kickFour,
            LoveriotTrackFactory::loveriot909end,
            LoveriotTrackFactory::loveriotStrngNoFx,
            LoveriotTrackFactory::loveriotHatLoop,
            LoveriotTrackFactory::loveriotRimStick,
            LoveriotTrackFactory::loveriotCutted,
            LoveriotTrackFactory::loveriotClap,
            LoveriotTrackFactory::loveriotBass,
            LoveriotTrackFactory::loveriotModSeq,
            LoveriotTrackFactory::loveriotDiscoDrum,
            LoveriotTrackFactory::loveriotDisco,
            track(LoveriotTrackFactory::loveriotCrashEnd).asFill(),
            track(LoveriotTrackFactory::loveriotSynth).withCC(PolySynth::kGlobalMute_cc, OFF),
            track(LoveriotTrackFactory::loveriotFreakEnd).withPitchOffset(7),
            track(SequenceTrackFactory::modularA)
                .withCC(PolySynth::kGlobalMute_cc, OFF),
            track(SequenceTrackFactory::drumMachine)
                .withCC(DrumMachine::kMuteAll_cc, OFF)

        });
    addOutMidiRules(seq, &kLoveriotLedRules);
    return seq;
}

Sequence LoveriotSequenceFactory::loveriotEnd()
{
    Sequence seq = buildSequence(
        8, 4, 0, "End", songTempo, true,
        {
            track(SequenceTrackFactory::kickFour).muted(),
            LoveriotTrackFactory::loveriotStrng,
            track(LoveriotTrackFactory::loveriotBass).muted(),
        });
    return seq;
}
