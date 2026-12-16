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
            LoveriotTrackFactory::loveriotHatLoop,
            LoveriotTrackFactory::loveriotRimStick,
            LoveriotTrackFactory::loveriotClap,
            LoveriotTrackFactory::loveriotModSeq,
            LoveriotTrackFactory::loveriotStereoHatLoop,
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

