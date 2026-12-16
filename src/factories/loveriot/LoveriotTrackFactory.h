#pragma once

#include "SequenceTrack.h"

class LoveriotTrackFactory
{
public:
    static SequenceTrack loveriotStrng(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotCutted(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotHatLoop(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotRimStick(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotClap(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotModSeq(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotStereoHatLoop(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotDisco(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotDiscoDrum(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotTriangle(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotCyril(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotDuhVoice(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotSynth(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotBass(tick_t lengthInTicks, tick_t startInTicks);
};
