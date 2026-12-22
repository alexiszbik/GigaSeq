#pragma once

#include "TrackPattern.h"
#include "LoveriotSamples.h"
#include "factories/MidiNotes.h"

namespace LoveriotPatterns
{

constexpr PatternStep kLoveriotStrngSteps[] = {
    {{Loveriot::lrStrng}, 127, 1},
    {},
    {},
    {},

    {},
    {},
    {},
    {}
};

MAKE_PATTERN(kLoveriotStrng, kLoveriotStrngSteps, 1);


constexpr PatternStep kLoveriotStrngNoFxSteps[] = {
    {{Loveriot::lrStrng2}, 127, 1},
    {},
    {},
    {},

    {},
    {},
    {},
    {}
};

MAKE_PATTERN(kLoveriotStrngNoFx, kLoveriotStrngNoFxSteps, 1);


constexpr PatternStep kLoveriotCuttedSteps[] = {
    {{Loveriot::lrCutted}, 127, 1},
};

MAKE_PATTERN(kLoveriotCutted, kLoveriotCuttedSteps, 1);


constexpr PatternStep kLoveriotHatLoopSteps[] = {
    {{Loveriot::lrTopa, Loveriot::lrHatstereoloop}, 127, 1},
    {},
    {},
    {}
};

MAKE_PATTERN(kLoveriotHatLoop, kLoveriotHatLoopSteps, 1);


constexpr PatternStep kLoveriotRimStickSteps[] = {
    _NO_STEP, _NO_STEP, _NO_STEP, _NO_STEP,
    STEP(Loveriot::lrRim), _NO_STEP, _NO_STEP, _NO_STEP,

    _NO_STEP, _NO_STEP, _NO_STEP, _NO_STEP,
    STEP(Loveriot::lrRim), _NO_STEP, _NO_STEP, _NO_STEP,

    _NO_STEP, _NO_STEP, _NO_STEP, _NO_STEP,
    STEP(Loveriot::lrRim), _NO_STEP, _NO_STEP, _NO_STEP,

    _NO_STEP, _NO_STEP, _NO_STEP, _NO_STEP,
    STEP(Loveriot::lrRim), _NO_STEP, _NO_STEP, _NO_STEP,

    _NO_STEP, _NO_STEP, _NO_STEP, _NO_STEP,
    STEP(Loveriot::lrRim), _NO_STEP, _NO_STEP, _NO_STEP,

    _NO_STEP, _NO_STEP, _NO_STEP, _NO_STEP,
    STEP(Loveriot::lrRim), _NO_STEP, _NO_STEP, _NO_STEP,

    _NO_STEP, _NO_STEP, _NO_STEP, _NO_STEP,
    STEP(Loveriot::lrRim), _NO_STEP, _NO_STEP, _NO_STEP,

    _NO_STEP, _NO_STEP, _NO_STEP, _NO_STEP,
    STEP(Loveriot::lrRim), _NO_STEP, _NO_STEP, STEP(Loveriot::lrStick),
};

MAKE_PATTERN(kLoveriotRimStick, kLoveriotRimStickSteps, 16);


constexpr PatternStep kLoveriotClapSteps[] = {
    _NO_STEP, _NO_STEP, _NO_STEP, _NO_STEP,
    _NO_STEP, _NO_STEP, _NO_STEP, _NO_STEP,

    _NO_STEP, STEP(Loveriot::lrClap), _NO_STEP, _NO_STEP,
    _NO_STEP, _NO_STEP, _NO_STEP, _NO_STEP,
};

MAKE_PATTERN(kLoveriotClap, kLoveriotClapSteps, 8);


constexpr PatternStep kLoveriotModSeqSteps[] = {
    {{Loveriot::lrModseq}, 127, 1}, {}
};

MAKE_PATTERN(kLoveriotModSeq, kLoveriotModSeqSteps, 1);


constexpr PatternStep kLoveriotDiscoSteps[] = {
    {{Loveriot::lrDisco}, 127, 1},
    {}
};

MAKE_PATTERN(kLoveriotDisco, kLoveriotDiscoSteps, 1);


constexpr PatternStep kLoveriotDiscoDrumSteps[] = {
    {{Loveriot::lrDiscodrstereo}, 127, 1},
};

MAKE_PATTERN(kLoveriotDiscoDrum, kLoveriotDiscoDrumSteps, 2);


#define _DUH \
STEP(Loveriot::lrDuh1), _NO_STEP, STEP(Loveriot::lrDuh2), _NO_STEP, \
STEP(Loveriot::lrDuh3), STEP(Loveriot::lrDuh2), _NO_STEP

constexpr PatternStep kLoveriotDuhVoiceSteps[] = {
    _NO_STEP, _NO_STEP, _DUH, _DUH, _DUH, _DUH, STEP(Loveriot::lrDuh1), _NO_STEP, STEP(Loveriot::lrDuh2), _NO_STEP,
    _DUH, _DUH, _DUH, _DUH, STEP(Loveriot::lrDuh1), _NO_STEP, 
};

MAKE_PATTERN(kLoveriotDuhVoice, kLoveriotDuhVoiceSteps, 16);

#define _SYNTH_PATTERN \
STEP(Dd3), _NO_STEP, STEP(D3), _NO_STEP, \
STEP(Cd3), STEP(D3), _NO_STEP

constexpr PatternStep kLoveriotSynthSteps[] = {
    _NO_STEP, _NO_STEP, _SYNTH_PATTERN, _SYNTH_PATTERN, _SYNTH_PATTERN, _SYNTH_PATTERN, _NO_STEP, _NO_STEP, _NO_STEP, _NO_STEP,
    _SYNTH_PATTERN, _SYNTH_PATTERN, _SYNTH_PATTERN, _SYNTH_PATTERN, _NO_STEP, _NO_STEP, 
};

MAKE_PATTERN(kLoveriotSynth, kLoveriotSynthSteps, 16);


constexpr PatternStep kLoveriotBassSteps[] = {
    _NO_STEP, STEP(D2), _NO_STEP, _NO_STEP,
    STEP(D2), _NO_STEP, _NO_STEP, STEP(D2), 
    _NO_STEP, _NO_STEP, STEP(D2), _NO_STEP, 
    _NO_STEP, STEP(D2), _NO_STEP, _NO_STEP, 

    STEP(D2), _NO_STEP, _NO_STEP, STEP(D2), 
    _NO_STEP, _NO_STEP, STEP(D2), _NO_STEP, 
    _NO_STEP, STEP(D2), _NO_STEP, _NO_STEP, 
    STEP(D2), _NO_STEP, _NO_STEP, STEP(D2), 
    
    _NO_STEP, _NO_STEP, STEP(D2), _NO_STEP, 
    _NO_STEP, STEP(D2), _NO_STEP, _NO_STEP, 
    STEP(D2), _NO_STEP, _NO_STEP, STEP(D2), 
    _NO_STEP, _NO_STEP, STEP(D2), _NO_STEP, 
    
    _NO_STEP, STEP(D2), _NO_STEP, _NO_STEP, 
    STEP(D2), _NO_STEP, _NO_STEP, STEP(D2), 
    _NO_STEP, _NO_STEP, STEP(D2), _NO_STEP, 
    _NO_STEP, STEP(D2), _NO_STEP, _NO_STEP
};

MAKE_PATTERN(kLoveriotBass, kLoveriotBassSteps, 16);

constexpr PatternStep kLoveriotDuhVoiceBSteps[] = {
    _NO_STEP, _NO_STEP, _NO_STEP, _NO_STEP, 
    _NO_STEP, _NO_STEP, _NO_STEP, _NO_STEP, 
    _NO_STEP, _NO_STEP, _NO_STEP, _NO_STEP, 
    _NO_STEP, _NO_STEP, _NO_STEP, _NO_STEP, 

    _NO_STEP, _NO_STEP, _DUH, _DUH
};

MAKE_PATTERN(kLoveriotDuhVoiceB, kLoveriotDuhVoiceBSteps, 16);


constexpr PatternStep kLoveriotSynthBreakSteps[] = {
    STEP(D3), _NO_STEP, _SYNTH_PATTERN, _SYNTH_PATTERN, _SYNTH_PATTERN, _SYNTH_PATTERN, STEP(Dd3), _NO_STEP
};

MAKE_PATTERN(kLoveriotSynthBreak, kLoveriotSynthBreakSteps, 16);

#define HAT_O {{Loveriot::tr909hatO03}}
#define HAT_C {{Loveriot::tr909hatC01}}
#define CLAP {{Loveriot::tr909clap}}

constexpr PatternStep kLoveriot909endSteps[] = {
    _NO_STEP, _NO_STEP, HAT_O, _NO_STEP,
    CLAP, _NO_STEP, HAT_O, _NO_STEP,
    HAT_C, HAT_C, HAT_O, HAT_C,
    CLAP, _NO_STEP, HAT_O, HAT_C,
};

MAKE_PATTERN(kLoveriot909end, kLoveriot909endSteps, 16);

} // namespace LoveriotPatterns


#undef _DUH
#undef _SYNTH_PATTERN 
#undef HAT_O
#undef HAT_O
#undef CLAP