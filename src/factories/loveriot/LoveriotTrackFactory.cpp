#include "LoveriotTrackFactory.h"

#include "factories/loveriot/LoveriotPatterns.h"
#include "factories/TrackPatternBuilder.h"
#include "MidiConst.h"


SequenceTrack LoveriotTrackFactory::loveriotStrng(tick_t lengthInTicks, tick_t startInTicks) {
    SequenceTrack track("Strng", MidiChannel::kSampler);
    track.setPattern(LoveriotPatterns::kLoveriotStrng, lengthInTicks, startInTicks);
    return track;
}

SequenceTrack LoveriotTrackFactory::loveriotCutted(tick_t lengthInTicks, tick_t startInTicks) {
    SequenceTrack track("Cutted", MidiChannel::kSampler);
    track.setPattern(LoveriotPatterns::kLoveriotCutted, lengthInTicks, startInTicks);
    return track;
}


SequenceTrack LoveriotTrackFactory::loveriotHatLoop(tick_t lengthInTicks, tick_t startInTicks) {
    SequenceTrack track("HatLoop", MidiChannel::kSampler);
    track.setPattern(LoveriotPatterns::kLoveriotHatLoop, lengthInTicks, startInTicks);
    return track;
}

SequenceTrack LoveriotTrackFactory::loveriotRimStick(tick_t lengthInTicks, tick_t startInTicks) {
    SequenceTrack track("RimStick", MidiChannel::kSampler);
    track.setPattern(LoveriotPatterns::kLoveriotRimStick, lengthInTicks, startInTicks);
    return track;
}

SequenceTrack LoveriotTrackFactory::loveriotClap(tick_t lengthInTicks, tick_t startInTicks) {
    SequenceTrack track("Clap", MidiChannel::kSampler);
    track.setPattern(LoveriotPatterns::kLoveriotClap, lengthInTicks, startInTicks);
    return track;
}

SequenceTrack LoveriotTrackFactory::loveriotModSeq(tick_t lengthInTicks, tick_t startInTicks) {
    SequenceTrack track("ModSeq", MidiChannel::kSampler);
    track.setPattern(LoveriotPatterns::kLoveriotModSeq, lengthInTicks, startInTicks);
    return track;
}

SequenceTrack LoveriotTrackFactory::loveriotDisco(tick_t lengthInTicks, tick_t startInTicks) {
    SequenceTrack track("Disco", MidiChannel::kSampler);
    track.setPattern(LoveriotPatterns::kLoveriotDisco, lengthInTicks, startInTicks);
    return track;
}

SequenceTrack LoveriotTrackFactory::loveriotDiscoDrum(tick_t lengthInTicks, tick_t startInTicks) {
    SequenceTrack track("DiscoDrum", MidiChannel::kSampler);
    track.setPattern(LoveriotPatterns::kLoveriotDiscoDrum, lengthInTicks, startInTicks);
    return track;
}

SequenceTrack LoveriotTrackFactory::loveriotTriangle(tick_t lengthInTicks, tick_t startInTicks) {
    SequenceTrack track("Triangle", MidiChannel::kSampler);
    SequenceDesc desc;
    desc.notes = {
        {Loveriot::lrLooptriangle}
    };
    desc.rate = 0.25;
    makeSequenceTrack(track, desc, lengthInTicks, startInTicks);
    return track;
}

SequenceTrack LoveriotTrackFactory::loveriotCyril(tick_t lengthInTicks, tick_t startInTicks) {
    SequenceTrack track("Cyril", MidiChannel::kSampler);

    SequenceDesc desc;
    desc.notes = {
        {}, {Loveriot::lrCyril}, {}, {}, {}, {}, {}, {},
        {}, {}, {}, {}, {}, {}, {}, {},
        {}, {}, {}, {}, {}, {}, {}, {},
        {}, {}, {}, {}, {}, {}, {}, {},

        {}, {}, {}, {}, {}, {}, {}, {},
        {}, {}, {}, {}, {}, {}, {}, {},
        {}, {}, {}, {}, {}, {}, {}, {},
        {}, {}, {}, {}, {}, {}, {}, {},
    };
    desc.rate = 8;
    makeSequenceTrack(track, desc, lengthInTicks, startInTicks);
    
    return track;
}

SequenceTrack LoveriotTrackFactory::loveriotDuhVoice(tick_t lengthInTicks, tick_t startInTicks) {
    SequenceTrack track("DuhVoice", MidiChannel::kSampler);
    track.setPattern(LoveriotPatterns::kLoveriotDuhVoice, lengthInTicks, startInTicks);
    return track;
}

SequenceTrack LoveriotTrackFactory::loveriotSynth(tick_t lengthInTicks, tick_t startInTicks) {
    SequenceTrack track("Synth", MidiChannel::kPoly);
    track.setPattern(LoveriotPatterns::kLoveriotSynth, lengthInTicks, startInTicks);
    return track;
}

SequenceTrack LoveriotTrackFactory::loveriotBass(tick_t lengthInTicks, tick_t startInTicks) {
    SequenceTrack track("Bass", MidiChannel::kBass);
    track.setPattern(LoveriotPatterns::kLoveriotBass, lengthInTicks, startInTicks);
    track.addPitchBend({0, pitchBendValue(0)});

    uint8_t barCount = lengthInTicks/TickHelper::kOneBarTick4_4;

    for (uint8_t bar = 0; bar < barCount; bar = bar + 8) {
        tick_t eightBars = (bar + 1) * 8 * TickHelper::TickHelper::kOneBarTick4_4;
        tick_t pbStart = eightBars - TICK(1);
        tick_t pbClimax = eightBars - TICK(0,2);
        tick_t pbEnd = eightBars;
        track.addPitchBendAutomation({pbStart, pbClimax, pitchBendValue(0), pitchBendValue(0.4)});
        track.addPitchBendAutomation({pbClimax, pbEnd, pitchBendValue(0.4), pitchBendValue(0)});

    }

    return track;
}

SequenceTrack LoveriotTrackFactory::loveriotRiz(tick_t lengthInTicks, tick_t startInTicks) {
    SequenceTrack track("Riser", MidiChannel::kSampler);
    makeRiser(track, Loveriot::lrFlangerrise, lengthInTicks, TICK(2));
    return track;
}

SequenceTrack LoveriotTrackFactory::loveriotFirstDropEvents(tick_t lengthInTicks, tick_t startInTicks) {
    SequenceTrack track("FirstDropEvents", MidiChannel::kSampler);
    makeRiser(track, Loveriot::lrRiser2, TICK(8), TICK(1));
    addSingleNote(track, Loveriot::lrBoomdown, TICK(8));
    addSingleNote(track, Loveriot::lrJmjarp, TICK(8));

    return track;
}

SequenceTrack LoveriotTrackFactory::loveriotDetunedSynth(tick_t lengthInTicks, tick_t startInTicks) {
    SequenceTrack track("DetunedSynth", MidiChannel::kPoly);
    track.setPattern(LoveriotPatterns::kLoveriotDetunedSynth, lengthInTicks, startInTicks);
    return track;
}

SequenceTrack LoveriotTrackFactory::loveriotHuhVoice(tick_t lengthInTicks, tick_t startInTicks) {
    SequenceTrack track("HuhVoice", MidiChannel::kSampler);
    makeRiser(track, Loveriot::lrHou, lengthInTicks, TICK(1));
    addSingleNote(track, Loveriot::lrStop, lengthInTicks - TickHelper::kTicksPerQuarterNote);
    return track;
}


SequenceTrack LoveriotTrackFactory::loveriotDoorSlam(tick_t lengthInTicks, tick_t startInTicks) {
    SequenceTrack track("DoorSlam", MidiChannel::kSampler);
    addSingleNote(track, Loveriot::lrDoorSlam);
    return track;
}

SequenceTrack LoveriotTrackFactory::loveriotDuhVoiceB(tick_t lengthInTicks, tick_t startInTicks) {
    SequenceTrack track("DuhVoice", MidiChannel::kSampler);
    track.setPattern(LoveriotPatterns::kLoveriotDuhVoiceB, lengthInTicks, startInTicks);
    return track;
}

SequenceTrack LoveriotTrackFactory::loveriotSynthBreak(tick_t lengthInTicks, tick_t startInTicks) {
    SequenceTrack track("SynthBreak", MidiChannel::kPoly);
    track.setPattern(LoveriotPatterns::kLoveriotSynthBreak, lengthInTicks, startInTicks);
    return track;
}

SequenceTrack LoveriotTrackFactory::loveriotSnareRoll(tick_t lengthInTicks, tick_t startInTicks) {
    SequenceTrack track("SnareRoll", MidiChannel::kSampler);

    uint8_t snare = Loveriot::lrSnare;
    makeRoll(track, {snare},  TICK(7), TICK(8), 60, 120);
    makeRoll(track, {snare},  TICK(0,2), TICK(15), 120, 127, {{1}}, 32);

    return track;
}
