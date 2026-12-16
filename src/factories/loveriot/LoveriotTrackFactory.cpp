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

SequenceTrack LoveriotTrackFactory::loveriotStereoHatLoop(tick_t lengthInTicks, tick_t startInTicks) {
    SequenceTrack track("StereoHatLoop", MidiChannel::kSampler);
    track.setPattern(LoveriotPatterns::kLoveriotStereoHatLoop, lengthInTicks, startInTicks);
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
    return track;
}
