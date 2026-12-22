#include "TogetherSequenceFactory.h"

#include "midieffects/ArpeggiatorEffect.h"
#include "factories/SequenceBuilder.h"
#include "factories/SequenceTrackFactory.h"
#include "factories/together/TogetherTrackFactory.h"
#include "factories/together/TogetherSamples.h"
#include "midiinrules/TransposeInMidiRules.h"
#include "MidiConst.h"


namespace {
constexpr uint8_t songTempo = 130;

ArpeggiatorEffect kTogetherModArp(2, 16, ArpDirection::DownUp);
ArpeggiatorEffect kTogetherDX7Arp(0, 8, ArpDirection::DownUp);

}

Sequence TogetherSequenceFactory::togetherIntro()
{
    Sequence seq = buildSequence(
        16, 4, 8, "Intro", songTempo, true,
        {
            track(TogetherTrackFactory::togetherArp).withMidiEffect(&kTogetherModArp),
            track(TogetherTrackFactory::togetherBassIntro).muted(),
            track(SequenceTrackFactory::gtrPedal).withProgramChange(HXStomp::kBass),
            track(SequenceTrackFactory::gtrLoop).withProgramChange(BossRC::kTogetherA),
            track(SequenceTrackFactory::microfreak).withProgramChange(Microfreak::kTogetherLead),
            track(SequenceTrackFactory::midiLoop)
                .withNote(MidiLoop::kSelectPoly)
                .withCC(MidiLoop::kBarCount_cc, 4)
                .withCC(MidiLoop::kArpMode_cc, OFF)
                .withCC(MidiLoop::kRecord_cc, OFF),
            SequenceTrackFactory::matrixKill
        });

    addProgramChangeTrack(seq, "Poly pgm", MidiChannel::kPoly, PolySynth::kTogetherIntro);
    addInMidiRules(seq, &kTransposeInMidiRules, 12);
    return seq;
}

Sequence TogetherSequenceFactory::togetherSample()
{
    Sequence seq = buildSequence(
        16, 4, 8, "Sample", songTempo, true,
        {
            track(TogetherTrackFactory::togetherArp).withMidiEffect(&kTogetherModArp),
            TogetherTrackFactory::togetherHiDrum,
            track(TogetherTrackFactory::togetherSample).muted(),
            track(TogetherTrackFactory::togetherDX7).withMidiEffect(&kTogetherDX7Arp).muted(),
            track(SequenceTrackFactory::midiLoop).withCC(MidiLoop::kRecord_cc, ON),
            track(SequenceTrackFactory::polySynth).withProgramChange(PolySynth::kTogetherChords),
            track(SequenceTrackFactory::vocoder)
                .withCC(Vocoder::kPlayMode_cc, 127)
                .withCC(Vocoder::kGlide_cc, 0)
                .withCC(Vocoder::kRelease_cc, 42)
                .withCC(Vocoder::kOscMix_cc, 89)
                .withCC(Vocoder::kOscAWaveform_cc, 127)
                .withCC(Vocoder::kOscBWaveform_cc, 0)
                .withCC(Vocoder::kOscAPwm_cc, 64)
                .withCC(Vocoder::kOscBPwm_cc, 64),
            track(SequenceTrackFactory::midiLoop)
                .withNote(MidiLoop::kSelectMicrofreak)
                .withCC(MidiLoop::kBarCount_cc, 4)
                .withCC(MidiLoop::kRecord_cc, ON),
            track(TogetherTrackFactory::togetherBassIntro)

        });
    addInMidiRules(seq, &kTransposeInMidiRules, 12);
    return seq;
}

Sequence TogetherSequenceFactory::togetherKick()
{
    return buildSequence(
        8, 4, 0, "Kick", songTempo, true,
        {
            track(TogetherTrackFactory::togetherArp).withMidiEffect(&kTogetherModArp),
            TogetherTrackFactory::togetherHiDrum,
            track(TogetherTrackFactory::togetherSample).withCC(13, 127),
            track(TogetherTrackFactory::togetherDX7).withMidiEffect(&kTogetherDX7Arp),
            SequenceTrackFactory::kickFour,
            track(SequenceTrackFactory::matrix).withProgramChange(LedMatrix::kTogether_vuIntro),
            track(TogetherTrackFactory::togetherLedBlinkBlue).withCC(LedStrips::kDecay_cc, 30),
        });
}

Sequence TogetherSequenceFactory::togetherVocoder()
{
    return buildSequence(
        16, 4, 16, "Vocoder", songTempo, false,
        {
            track(TogetherTrackFactory::togetherArp).withMidiEffect(&kTogetherModArp),
            TogetherTrackFactory::togetherHiDrum,
            track(TogetherTrackFactory::togetherSample).withCC(13, 63),
            track(TogetherTrackFactory::togetherDX7).withMidiEffect(&kTogetherDX7Arp),
            SequenceTrackFactory::kickFour,
            TogetherTrackFactory::togetherVocoder,
            track(SequenceTrackFactory::gtrPedal)
                .withProgramChange(HXStomp::kTogetherChorus)
                .withCC(HXStomp::kTogetherChorus_ccVolume, 0, TICK(0,1)),
            track(SequenceTrackFactory::microfreak).withProgramChange(Microfreak::kWaterBass),
            track(SequenceTrackFactory::midiLoop).withNote(MidiLoop::kEraseAll)
        });
}

Sequence TogetherSequenceFactory::togetherPause()
{
    return buildSequence(
        8, 4, 0, "Pause", songTempo, true,
        {
            track(TogetherTrackFactory::togetherArp).withMidiEffect(&kTogetherModArp),
            TogetherTrackFactory::togetherHatsOnly,
            TogetherTrackFactory::togetherSample,
            track(TogetherTrackFactory::togetherDX7).withMidiEffect(&kTogetherDX7Arp),
            track(SequenceTrackFactory::gtrPedal).withCC(HXStomp::kTogetherChorus_ccVolume, 127),
            SequenceTrackFactory::gtrLoopMute,
            track(SequenceTrackFactory::matrix).withProgramChange(LedMatrix::kTogether_circles),
            track(SequenceTrackFactory::ledStrips).withNote(LedStrips::kBlue_ALL, 127, 0, TICK(8))
        });
}

Sequence TogetherSequenceFactory::togetherClimax()
{
    return buildSequence(
        16, 4, 0, "Climax", songTempo, false,
        {
            track(TogetherTrackFactory::togetherArp).withMidiEffect(&kTogetherModArp),
            TogetherTrackFactory::togetherHiDrum,
            track(TogetherTrackFactory::togetherSample).withCC(13, 127),
            track(TogetherTrackFactory::togetherDX7).withMidiEffect(&kTogetherDX7Arp),
            SequenceTrackFactory::kickFour,
            track(SequenceTrackFactory::gtrPedal).withCC(HXStomp::kTogetherChorus_ccDrive, 127),
            SequenceTrackFactory::gtrLoopUnmute,
            track(SequenceTrackFactory::matrix).withProgramChange(LedMatrix::kTogether_vuRainbow),
            track(SequenceTrackFactory::ledStrips)
                .withNote(LedStrips::kRainbow_note, 127, 0, TICK(16))
                .withCC(LedStrips::kRainbowSpeed_cc, 14),
            track(SequenceTrackFactory::drumMachine)
                .withNote(Together::tgtAh)
                .withCC(DrumMachine::kPerformMode_cc, OFF)
        });
}

Sequence TogetherSequenceFactory::togetherRepeat()
{
    return buildSequence(
        4, 4, 0, "Repeat", songTempo, false,
        {
            track(TogetherTrackFactory::togetherArp).withMidiEffect(&kTogetherModArp),
            TogetherTrackFactory::togetherHatsOnly,
            TogetherTrackFactory::togetherSampleRepeat,
            track(TogetherTrackFactory::togetherDX7).withMidiEffect(&kTogetherDX7Arp),
            TogetherTrackFactory::togetherKickRepeat,
            TogetherTrackFactory::togetherExtraBass,
            TogetherTrackFactory::togetherEndRiser,
            SequenceTrackFactory::gtrLoopErase,
            track(SequenceTrackFactory::ledStrips)
                .withNote(LedStrips::kRainbow_note, 127, 0, TICK(4))
                .withCC(LedStrips::kRainbowSpeed_cc, 2)
                .withCC(LedStrips::kDecay_cc, 0),
            track(SequenceTrackFactory::polySynth).withProgramChange(PolySynth::kTogetherChords),
        });

        
}

Sequence TogetherSequenceFactory::togetherPartB()
{
    return buildSequence(
        16, 4, 8, "PartB", 130, true,
        {
            TogetherTrackFactory::togetherPartBSampleCut,
            TogetherTrackFactory::togetherPartBSynth,
            //track(TogetherTrackFactory::togetherPartBAh).muted(),
            track(TogetherTrackFactory::togetherPartBDaDaDa).muted(),
            track(SequenceTrackFactory::gtrPedal)
                .withCC(HXStomp::kTogetherChorus_ccDrive, 0)
                .withProgramChange(HXStomp::kTogetherEnd, TICK(5)),
            track(SequenceTrackFactory::gtrLoop).withProgramChange(BossRC::kTogetherB, TICK(5)),
            track(SequenceTrackFactory::midiLoop)
                .withNote(MidiLoop::kSelectBass)
                .withCC(MidiLoop::kBarCount_cc, 4),
            SequenceTrackFactory::matrixKill
        });
}

Sequence TogetherSequenceFactory::togetherPartBWithHats()
{
    return buildSequence(
        16, 4, 0, "PartBHats", songTempo, false,
        {
            TogetherTrackFactory::togetherPartBSampleCut,
            TogetherTrackFactory::togetherPartBSynth,
            //TogetherTrackFactory::togetherPartBAh,
            TogetherTrackFactory::togetherPartBDaDaDa,
            TogetherTrackFactory::togetherHatsOnly,
            track(TogetherTrackFactory::togetherBassLed).withCC(LedStrips::kDecay_cc, 80),
            track(SequenceTrackFactory::sampler).withCC(Sampler::kPanLfoAmount_cc, 127)
        });
}

Sequence TogetherSequenceFactory::togetherPartBDrums()
{
    return buildSequence(
        16, 4, 8, "PartBDrums", songTempo, true,
        {
            TogetherTrackFactory::togetherPartBSynth,
            //TogetherTrackFactory::togetherPartBAh,
            TogetherTrackFactory::togetherHiDrum,
            SequenceTrackFactory::kickFour,
            track(TogetherTrackFactory::togetherPartBJC).muted(),
            track(TogetherTrackFactory::togetherBassEnd).muted(),
            track(TogetherTrackFactory::togetherPartBTambourin).muted(),
            track(SequenceTrackFactory::polySynth).withCC(PolySynth::kFilterCutoff_cc, 3)
        });
}

Sequence TogetherSequenceFactory::togetherPartBClimax()
{
    return buildSequence(
        8, 4, 0, "PartBClimax", songTempo, true,
        {
            TogetherTrackFactory::togetherPartBSynth,
            //TogetherTrackFactory::togetherPartBAh,
            TogetherTrackFactory::togetherHiDrum,
            SequenceTrackFactory::kickFour,
            TogetherTrackFactory::togetherPartBJC,
            TogetherTrackFactory::togetherPartBTambourin,
            TogetherTrackFactory::togetherPartBCymbal,
            TogetherTrackFactory::togetherBassEnd,
            track(TogetherTrackFactory::togetherEndRiser).withMuteEvent(0).asFill(),
            track(TogetherTrackFactory::togetherLedBlinkClimax).withCC(LedStrips::kDecay_cc, 44)
        });
}

Sequence TogetherSequenceFactory::togetherEnd()
{
    Sequence seq = buildSequence(
        4, 4, 3, "End", songTempo, true,
        {
            //track(SequenceTrackFactory::modularA).withCC(ModularA::kGlobalMute_cc, ON),
            track(SequenceTrackFactory::gtrLoopErase),
            track(SequenceTrackFactory::midiLoop)
                .withNote(MidiLoop::kEraseAll),
            track(SequenceTrackFactory::sampler).withCC(Sampler::kPanLfoAmount_cc, 0)

        });
    return seq;
}
