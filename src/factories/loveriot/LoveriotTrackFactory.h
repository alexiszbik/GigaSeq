#pragma once

#include "SequenceTrack.h"

class LoveriotTrackFactory
{
public:
    static SequenceTrack loveriotStrng(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotStrngNoFx(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotCutted(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotHatLoop(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotRimStick(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotClap(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotModSeq(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotDisco(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotDiscoDrum(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotTriangle(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotCyril(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotDuhVoice(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotSynth(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotBass(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotRiz(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotFirstDropEvents(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotHuhVoice(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotDoorSlam(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotDuhVoiceB(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotDropEvents(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotSynthBreak(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotSnareRoll(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriot909end(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotCrashEnd(tick_t lengthInTicks, tick_t startInTicks);
    static SequenceTrack loveriotFreakEnd(tick_t lengthInTicks, tick_t startInTicks);
};
