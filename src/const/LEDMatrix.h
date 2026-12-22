#pragma once

#include <cstdint>

namespace LedMatrix {

#define _MATRIX_PRESET(song, preset, nbr) constexpr uint8_t k##song##_##preset = nbr
#define _MATRIX_PRESET_NOTE(song, preset, command, nbr) constexpr uint8_t k##song##_##preset##_##command##_note = nbr

constexpr uint8_t kKill = 16; //Maybe prepare a specific program for this ?

// === Together ===
//TO do ...
_MATRIX_PRESET(Together, vuIntro, 43); //?
_MATRIX_PRESET(Together, circles, 44); //?
_MATRIX_PRESET(Together, vuRainbow, 45); //?

// === Water ===
_MATRIX_PRESET(Water, oscBlue, 24);
_MATRIX_PRESET(Water, turnstile, 25);
_MATRIX_PRESET(Water, oscBlueWhite, 26);

_MATRIX_PRESET_NOTE(Water, osc, squareA, 48);
_MATRIX_PRESET_NOTE(Water, osc, squareB, 49);
_MATRIX_PRESET_NOTE(Water, osc, squareC, 50);
_MATRIX_PRESET_NOTE(Water, osc, squareD, 51);

_MATRIX_PRESET_NOTE(Water, osc, off, 60);
_MATRIX_PRESET_NOTE(Water, osc, squareOff, 61);

// === Falling ===
//TO do ...
_MATRIX_PRESET(Falling, turnstile, 25);
_MATRIX_PRESET(Falling, squares, 17);
_MATRIX_PRESET(Falling, drops, 6);

// === Closer ===
_MATRIX_PRESET(Closer, lasers, 8);
_MATRIX_PRESET(Closer, plasma, 7);
_MATRIX_PRESET(Closer, smileys, 9);

// === Fantasy ===
_MATRIX_PRESET(Fantasy, signA, 30);
_MATRIX_PRESET(Fantasy, signB, 31);
_MATRIX_PRESET(Fantasy, signC, 32);

// === Bibimbap ===
_MATRIX_PRESET(Bibimbap, vu, 35);
_MATRIX_PRESET_NOTE(Bibimbap, vu, noteA, 36);
_MATRIX_PRESET_NOTE(Bibimbap, vu, noteB, 37);
_MATRIX_PRESET(Bibimbap, vortex, 36);

// === U & I ===
_MATRIX_PRESET(UandI, noise, 19);
_MATRIX_PRESET(UandI, wash, 20);
_MATRIX_PRESET(UandI, explode, 59);

// === Friendship ===
_MATRIX_PRESET(Friendship, rain, 22); //?
_MATRIX_PRESET(Friendship, kaomjis, 18); //?
_MATRIX_PRESET(Friendship, sign, 46);
_MATRIX_PRESET(Friendship, rainbowSign, 47);

_MATRIX_PRESET_NOTE(Friendship, sign, noteA, 36);
_MATRIX_PRESET_NOTE(Friendship, sign, noteB, 37);
_MATRIX_PRESET_NOTE(Friendship, sign, noteC, 38);

// === Tir3d ===
_MATRIX_PRESET(Tired, sticks, 15); //?
_MATRIX_PRESET(Tired, starTour, 42); //?

// === Love riot ===
_MATRIX_PRESET(Loveriot, hearth, 50); //?

#undef _MATRIX_PRESET
#undef _MATRIX_PRESET_NOTE

}
