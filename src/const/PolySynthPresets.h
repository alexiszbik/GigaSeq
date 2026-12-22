#pragma once

#include <cstdint>

namespace PolySynth {
#define _POLY_PRESET(preset, nbr) constexpr uint8_t k##preset = nbr - 1
#define _POLY_CC(name, nbr) constexpr uint8_t k##name##_cc = nbr

_POLY_PRESET(TogetherIntro, 1);
_POLY_PRESET(TogetherChords, 2);
_POLY_PRESET(WaterSqr, 3);
_POLY_PRESET(SlowStr, 4);
_POLY_PRESET(FilterStr, 5);
_POLY_PRESET(BigLead, 6);
_POLY_PRESET(Rave, 7);
_POLY_PRESET(TiredEnd, 8);
_POLY_PRESET(FallingEnd, 9);

_POLY_PRESET(Closer, 12);
_POLY_PRESET(FriendshipBass, 13);
_POLY_PRESET(FantasyChords, 16);

_POLY_PRESET(LoveRiotPluck, 17);


// Synth part
_POLY_CC(ModWheel, 1);
_POLY_CC(PlayMode, 10);
_POLY_CC(Glide, 11);
_POLY_CC(Volume, 12);
_POLY_CC(OscWaveformA, 13);
_POLY_CC(OscOctaveA, 14);
_POLY_CC(OscWaveformB, 15);
_POLY_CC(OscTuneB, 16);
_POLY_CC(OscNoise, 17);
_POLY_CC(OscMix, 18);
_POLY_CC(FilterCutoff, 19);
_POLY_CC(FilterRes, 20);
_POLY_CC(FilterEnv, 21);
_POLY_CC(Attack, 22);
_POLY_CC(Decay, 23);
_POLY_CC(Sustain, 24);
_POLY_CC(HighPass, 25);
_POLY_CC(LfoTypeA, 26);
_POLY_CC(LfoDestinationA, 27);
_POLY_CC(LfoRateA, 28);
_POLY_CC(LfoAmountA, 29);
_POLY_CC(LfoTypeB, 30);
_POLY_CC(LfoDestinationB, 31);
_POLY_CC(LfoRateB, 32);
_POLY_CC(LfoAmountB, 33);
_POLY_CC(GlobalOctave, 34);
_POLY_CC(Keyboard, 35);
_POLY_CC(Release, 36);
_POLY_CC(AlwaysGlide, 37);
_POLY_CC(LfoRetriggerA, 38);
_POLY_CC(LfoRetriggerB, 39);
_POLY_CC(LfoSyncA, 40);
_POLY_CC(LfoSyncB, 41);
_POLY_CC(Retrigger, 42);

// FX part (MultiFX1, same channel)
_POLY_CC(GlobalMute, 80);
_POLY_CC(DelayTime, 90);
_POLY_CC(DelayFeedback, 91);
_POLY_CC(DelayLevel, 92);
_POLY_CC(DelaySync, 93);
_POLY_CC(DelayPingPong, 94);
_POLY_CC(FreqShifterAmount, 95);
_POLY_CC(SlicerDepth, 96);
_POLY_CC(ReverbLevel, 97);
_POLY_CC(FlangerMix, 98);
_POLY_CC(FlangerSpeed, 99);
_POLY_CC(ChorusLevel, 100);
_POLY_CC(SidechainDepth, 101);
_POLY_CC(LooperRecord, 102); // value > 63 toggles
_POLY_CC(LooperClear, 103);  // value > 63 clears
_POLY_CC(LooperBars, 104);   // raw value 1 to 16



}

