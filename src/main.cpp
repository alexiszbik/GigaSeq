#include <Arduino_GigaDisplay_GFX.h>

#include "clock/Clock.h"
#include "SequencePool.h"
#include "hid/Knob.h"
#include "hid/KnobMacro.h"
#include "hid/Mux.h"
#include "hid/Switch.h"
#include "midi/EngineMidiBridge.h"
#include "midi/GigaMidiInOut.h"
#include "platform/ArduinoLogger.h"
#include "platform/MemoryMonitor.h"
#include "MidiChannel.h"
#include "MidiConst.h"
#include "task/TimedTask.h"
#include "view/SequencerView.h"

using namespace GigaSeq;

unsigned long currentTime = 0;

#define PUSH_PEDAL 2
#define PUSH_PEDAL_B 3

#define PUSH_PLAY 43
#define PUSH_NEXT 45
#define PUSH_PREV 47
#define PUSH_SONG 49
#define PUSH_MODE 51
#define TOGGLE_SCENE 53

#define KNOB_A A0
#define KNOB_B A1
#define KNOB_C A2
#define KNOB_D A3
#define KNOB_E A4

Switch pushPedal(PUSH_PEDAL);
Switch pushPedal_B(PUSH_PEDAL_B);
Switch pushPlay(PUSH_PLAY);
Switch pushNext(PUSH_NEXT);
Switch pushPrev(PUSH_PREV);
Switch pushSong(PUSH_SONG);
Switch pushMode(PUSH_MODE);

Knob knobA(KNOB_A);
Knob knobB(KNOB_B);
Knob knobC(KNOB_C);
Knob knobD(KNOB_D);
Knob knobE(KNOB_E);

Knob* const kKnobs[] = {&knobA, &knobB, &knobC, &knobD, &knobE};
constexpr uint8_t kKnobCount = sizeof(kKnobs) / sizeof(kKnobs[0]);

Mux mux(41, 33, 35, 37, 39);

MyDisplay display;
TransportClock transportClock;
GigaMidiInOut gigaMidi;
EngineMidiBridge midiBridge(gigaMidi);
ArduinoLogger logger;
SequencePool sequencePool = SequencePool::createDefault(midiBridge, logger);
SequencerView sequencerView;

const KnobMacroTarget kKnobETargets[] = {
    // channel, controller, min, max
    {MidiChannel::kBass, Bass::kHpfCutoff_cc, 0, 127},
    {MidiChannel::kSampler, Sampler::kDrumsHiPass_cc, 0, 127},
    {MidiChannel::kSampler, Sampler::kSamplerHiPass_cc, 0, 127},
};
KnobMacro knobEMacro(kKnobETargets);

// One slot per knob, nullptr when the knob has no macro.
KnobMacro* const kKnobMacros[kKnobCount] = {nullptr, nullptr, nullptr, nullptr, &knobEMacro};

uint8_t midiClockCounter = 0;
uint8_t beatTickCounter = 0;

constexpr uint8_t kGridCellCount = 16;

// pushSong toggles the grid between sequence tracks and the song list.
bool songSelectMode = false;

void resetTickCounters() {
    midiClockCounter = 0;
    beatTickCounter = 0;
}

void refreshTrackGrid() {
    sequencerView.clearTrackActivity();

    Sequence& sequence = sequencePool.current();
    const std::size_t trackCount = sequence.trackCount();

    for (uint8_t cell = 0; cell < kGridCellCount; ++cell) {
        if (cell < trackCount) {
            const SequenceTrack& track = sequence.track(cell);
            sequencerView.drawTrack(cell, track.name(), track.isMuted());
        } else {
            sequencerView.drawTrack(cell, "", false);
        }
    }
}

void refreshSongGrid() {
    sequencerView.clearTrackActivity();

    const std::size_t songCount = sequencePool.songCount();
    const std::size_t currentSong = sequencePool.currentSongIndex();

    for (uint8_t cell = 0; cell < kGridCellCount; ++cell) {
        if (cell < songCount) {
            const bool isCurrent = cell == currentSong;
            sequencerView.drawTrack(cell, sequencePool.song(cell).name(), isCurrent);
        } else {
            sequencerView.drawTrack(cell, "", false);
        }
    }
}

void refreshGrid() {
    if (songSelectMode) {
        refreshSongGrid();
    } else {
        refreshTrackGrid();
    }
}

void refreshHeaderTitles() {
    if (songSelectMode) {
        sequencerView.updateSongName("Select Song?");
        sequencerView.updateSequenceName("");
        return;
    }

    Sequence& sequence = sequencePool.current();
    sequencerView.updateSongName(sequencePool.currentSong().name());
    sequencerView.updateSequenceName(sequence.name());
}

void refreshViewFromPool() {
    Sequence& sequence = sequencePool.current();
    sequencerView.updateSequenceInfos(sequence.barCount());
    sequencerView.updateTransportState(transportClock.isPlaying());
    sequencerView.redrawLastKnob();
    refreshHeaderTitles();
    refreshGrid();
}

void onSequenceChanged() {
    refreshViewFromPool();
}

void onPendingChanged(PendingSwitch sw) {
    sequencerView.updatePending(sw);
}

void onTrackMuteChanged(uint8_t trackIndex, bool muted) {
    if (songSelectMode || trackIndex >= kGridCellCount) {
        return;
    }

    const SequenceTrack& track = sequencePool.current().track(trackIndex);
    sequencerView.drawTrack(trackIndex, track.name(), muted);
}

void onTempoChanged(uint8_t bpm) {
    sequencerView.updateBpm(bpm);
    transportClock.setTempo(bpm);
}

void startTransport() {
    sequencePool.resetCurrent();
    resetTickCounters();
    transportClock.start();
    midiBridge.sendStart();
}

void stopTransport() {
    transportClock.stop();
    midiBridge.sendStop();
    sequencePool.allNotesOff();
}

void onPlaybackStop() {
    stopTransport();
    sequencerView.updateTransportState(false);
}

void digitalInCheckCallback() {
    bool isPlaying = transportClock.isPlaying();
    if (pushPlay.isPushed()) {
        if (isPlaying) {
            stopTransport();
            sequencerView.updateTransportState(false);
        } else {
            startTransport();
            sequencerView.updateTransportState(true);
            sequencerView.updatePosition(1, 1);
        }
    }

    if (pushNext.isPushed() || pushPedal.isPushed() || pushPedal_B.isPushed()) {
        sequencePool.requestNext(!isPlaying);
    }

    if (pushPrev.isPushed()) {
        sequencePool.requestPrevious(!isPlaying);
    }

    if (pushSong.isPushed()) {
        songSelectMode = !songSelectMode;
        refreshHeaderTitles();
        refreshGrid();
    }
}

void analogInCheckCallback() {
    static uint8_t knobIndex = 0;

    Knob* knob = kKnobs[knobIndex];
    knob->update();
    if (knob->getChanged()) {
        sequencerView.updateKnobValue(knobIndex, knob->getValue());
        if (KnobMacro* macro = kKnobMacros[knobIndex]) {
            macro->apply(knob->getValue(), midiBridge);
        }
        knob->clearChanged();
    }

    knobIndex = (knobIndex + 1) % kKnobCount;
}

void selectSongFromGrid(uint8_t songIndex) {
    if (songIndex >= sequencePool.songCount()) {
        return;
    }

    const bool now = !transportClock.isPlaying();
    songSelectMode = false;
    sequencePool.requestSong(songIndex, now);

    // A queued switch does not change the sequence yet, so restore the track view here.
    // An immediate switch refreshes the view from onSequenceChanged.
    if (!now) {
        refreshHeaderTitles();
        refreshTrackGrid();
    }
}

void muxCallback() {
    mux.readNext();

    uint16_t pressed = mux.getChangedStates() & mux.getStates();

    if (songSelectMode) {
        for (uint8_t i = 0; pressed; ++i, pressed >>= 1) {
            if (pressed & 1) {
                selectSongFromGrid(i);
                break;
            }
        }
    } else {
        Sequence& sequence = sequencePool.current();
        for (uint8_t i = 0; pressed; ++i, pressed >>= 1) {
            if ((pressed & 1) && i < sequence.trackCount()) {
                SequenceTrack& track = sequence.track(i);
                track.setMuted(!track.isMuted());
            }
        }
    }

    mux.clearChangedStates();
}

void updateTrackActivity(unsigned long nowMs) {
    Sequence& sequence = sequencePool.current();
    const std::size_t trackCount = sequence.trackCount();

    for (uint8_t cell = 0; cell < kGridCellCount; ++cell) {
        if (cell >= trackCount || !sequence.track(cell).takeMidiOutput()) {
            continue;
        }

        if (!songSelectMode) {
            sequencerView.showTrackActivity(cell, sequence.track(cell).isMuted(), nowMs);
        }
    }

    if (!songSelectMode) {
        sequencerView.decayTrackActivity(nowMs);
    }
}

void displayCallback() {
    if (!sequencerView.isOverlayActive()) {
        sequencerView.processOne();
    }
    updateTrackActivity(currentTime);
}

TimedTask digitalInCheck(20, digitalInCheckCallback);
TimedTask analogInCheck(6, analogInCheckCallback);
TimedTask muxCheck(3, muxCallback);
TimedTask displayCheck(10, displayCallback);

void onClockTick(void* context) {
    (void)context;

    sequencePool.processTick();

    if (midiClockCounter == 0) {
        midiBridge.sendClock();
    }
    midiClockCounter++;
    if (midiClockCounter >= 4) {
        midiClockCounter = 0;
    }

    if (beatTickCounter == 0) {
        Sequence& current = sequencePool.current();
        sequencerView.updatePosition(current.currentBar() + 1, current.currentBeat() + 1);
    }

    beatTickCounter++;
    if (beatTickCounter >= TransportClock::kPpqn) {
        beatTickCounter = 0;
    }
}

void setup() {
    Serial.begin(9600);

    delay(100);

    display.begin();
    display.setRotation(1);

    mux.begin();

    sequencerView.begin(display);
    refreshViewFromPool();
    while (sequencerView.processOne()) {}

    HeapStats heapStats{};
    if (getHeapStats(heapStats)) {
        char memoryText[48];
        formatHeapStatsForDisplay(heapStats, memoryText, sizeof(memoryText));
        sequencerView.showTemporaryMessage(memoryText, 2000, millis());
    }

    gigaMidi.begin();
    gigaMidi.setInputHandler(&sequencePool);
    transportClock.begin(sequencePool.current().getTempo());
    transportClock.setOnTick(onClockTick);
    sequencePool.setOnSequenceChanged(onSequenceChanged);
    sequencePool.setOnTrackMuteChanged(onTrackMuteChanged);
    sequencePool.setOnTempoChanged(onTempoChanged);
    sequencePool.setOnPendingChanged(onPendingChanged);
    sequencePool.setOnPlaybackStop(onPlaybackStop);
}

void loop() {

    gigaMidi.read();
    if (gigaMidi.flush()) return;

    currentTime = millis();

    if (sequencerView.updateOverlay(currentTime)) {
        refreshViewFromPool();
    }

    if (digitalInCheck.update(currentTime)) return;
    if (analogInCheck.update(currentTime)) return;
    if (muxCheck.update(currentTime)) return;
    if (displayCheck.update(currentTime)) return;

    display.endWrite();


}
