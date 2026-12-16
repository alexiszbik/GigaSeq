#pragma once

#include "MidiInputHandler.h"
#include "MidiQueue.h"

#include <Arduino.h>
#include <MIDI.h>

namespace GigaSeq {

class GigaMidiInOut {
public:
    void begin(uint8_t channel = MIDI_CHANNEL_OMNI);
    void read();
    void setInputHandler(MidiInputHandler* handler) noexcept { inputHandler_ = handler; }

    void sendNoteOn(uint8_t note, uint8_t velocity, uint8_t channel);
    void sendNoteOff(uint8_t note, uint8_t velocity, uint8_t channel);
    void sendControlChange(uint8_t channel, uint8_t controller, uint8_t value);
    void sendProgramChange(uint8_t channel, uint8_t program);
    void sendPitchBend(uint8_t channel, uint16_t value);
    void sendClock();
    void sendStart();
    void sendStop();

    bool flush();

private:
    static void onNoteOn(byte channel, byte note, byte velocity);
    static void onNoteOff(byte channel, byte note, byte velocity);
    static void onControlChange(byte channel, byte control, byte value);

    // MIDI OUT through a single NPN buffer (e.g. 2N5551) inverts the signal,
    // so the UART TX line must be inverted to compensate.
    static constexpr bool kInvertTx = true;
    static void applyTxInversion();

    void write1(uint8_t b);
    void write2(uint8_t b1, uint8_t b2);
    void write3(uint8_t b1, uint8_t b2, uint8_t b3);

    static GigaMidiInOut* instance_;
    static MidiInputHandler* inputHandler_;
    MidiQueue queue_;
};

}  // namespace GigaSeq
