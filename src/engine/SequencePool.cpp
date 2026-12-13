#include "SequencePool.h"
#include "MidiConst.h"

#include "factories/together/TogetherSong.h"
#include "factories/water/WaterSong.h"
#include "factories/falling/FallingSong.h"
#include "factories/closer/CloserSong.h"
#include "factories/fantasy/FantasySong.h"
#include "factories/uandi/UandiSong.h"
#include "factories/tired/TiredSong.h"
#include "factories/friendship/FriendshipSong.h"
#include "factories/bibimbap/BibimbapSong.h"
#include "factories/loveriot/LoveRiotSong.h"

#include <cstdio>
#include <utility>

SequencePool* SequencePool::tempoCallbackTarget_ = nullptr;

SequencePool::SequencePool(MidiInOut& midi, Logger& logger)
    : midi_(midi)
    , logger_(logger)
{
    tempoCallbackTarget_ = this;
}

void SequencePool::add(Song song)
{
    song.attachMidi(midi_);
    songs_.push_back(std::move(song));
    wireTrackMuteCallbacks();
    wireTempoCallbacks();
}

std::size_t SequencePool::sequenceCount() const noexcept
{
    std::size_t count = 0;
    for (const Song& song : songs_) {
        count += song.size();
    }
    return count;
}

Song& SequencePool::currentSong()
{
    return songs_.at(currentSongIndex_);
}

const Song& SequencePool::currentSong() const
{
    return songs_.at(currentSongIndex_);
}

Song& SequencePool::song(std::size_t index)
{
    return songs_.at(index);
}

const Song& SequencePool::song(std::size_t index) const
{
    return songs_.at(index);
}

Sequence& SequencePool::current()
{
    return currentSong().sequence(currentSequenceIndex_);
}

const Sequence& SequencePool::current() const
{
    return currentSong().sequence(currentSequenceIndex_);
}

void SequencePool::resetCurrent()
{
    setPending(PendingSwitch::None);
    current().reset();
}

bool SequencePool::canAdvanceNext() const
{
    if (songs_.empty()) {
        return false;
    }

    if (currentSequenceIndex_ + 1 < currentSong().size()) {
        return true;
    }

    return currentSongIndex_ + 1 < songs_.size()
        && songs_[currentSongIndex_ + 1].size() > 0;
}

bool SequencePool::canAdvancePrevious() const
{
    if (songs_.empty()) {
        return false;
    }

    if (currentSequenceIndex_ > 0) {
        return true;
    }

    return currentSongIndex_ > 0
        && songs_[currentSongIndex_ - 1].size() > 0;
}

void SequencePool::queueSwitch(PendingSwitch direction)
{
    if (songs_.empty()) {
        return;
    }

    if (pendingSwitch_ == PendingSwitch::Next && direction == PendingSwitch::Previous) {
        logger_.info("Cancel next sequence.\n");
        setPending(PendingSwitch::None);
        return;
    }

    if (pendingSwitch_ == PendingSwitch::Previous && direction == PendingSwitch::Next) {
        logger_.info("Cancel previous sequence.\n");
        setPending(PendingSwitch::None);
        return;
    }

    if (pendingSwitch_ == PendingSwitch::JumpToSong) {
        logger_.info("Cancel song switch.\n");
        setPending(PendingSwitch::None);
        return;
    }

    if (pendingSwitch_ != PendingSwitch::None) {
        logger_.info("Already waiting to switch sequence.\n");
        return;
    }

    if (direction == PendingSwitch::Next && !canAdvanceNext()) {
        logger_.info("Already on last sequence.\n");
        return;
    }

    if (direction == PendingSwitch::Previous && !canAdvancePrevious()) {
        logger_.info("Already on first sequence.\n");
        return;
    }

    setPending(direction);

    if (direction == PendingSwitch::Next) {
        logger_.info("Next sequence queued - finishing current sequence...\n");
    } else {
        logger_.info("Previous sequence queued - finishing current sequence...\n");
    }
}

void SequencePool::setPending(PendingSwitch sw) {
    pendingSwitch_ = sw;

    if (sw == PendingSwitch::Next || sw == PendingSwitch::JumpToSequence || sw == PendingSwitch::JumpToSong) {
        current().unMuteFills();
    }
    
    if (onPendingChanged_) {
        onPendingChanged_(sw);
    }
}

void SequencePool::requestNext(bool now)
{
    if (now) {
        advanceToNext();
    } else {
        queueSwitch(PendingSwitch::Next);
    }
}

void SequencePool::requestPrevious(bool now)
{
    if (now) {
        advanceToPrevious();
    } else {
        queueSwitch(PendingSwitch::Previous);
    }
}

void SequencePool::queueSongSwitch(std::size_t songIndex)
{
    if (songs_.empty() || songIndex >= songs_.size() || songs_[songIndex].size() == 0) {
        logger_.info("Invalid song index.\n");
        return;
    }

    pendingSongIndex_ = songIndex;
    setPending(PendingSwitch::JumpToSong);

    char buffer[128];
    std::snprintf(
        buffer,
        sizeof(buffer),
        "Song '%s' queued - finishing current sequence...\n",
        songs_[songIndex].name());
    logger_.info(buffer);
}

void SequencePool::queueSequenceSwitch(std::size_t sequenceIndex)
{
    if (songs_.empty() || sequenceIndex >= currentSong().size() || currentSong().size() == 0) {
        logger_.info("Invalid song index.\n");
        return;
    }

    pendingSequenceIndex_ = sequenceIndex;
    setPending(PendingSwitch::JumpToSequence);

    char buffer[128];
    std::snprintf(
        buffer,
        sizeof(buffer),
        "Sequence '%s' queued - finishing current sequence...\n",
        currentSong().sequence(sequenceIndex).name());
    logger_.info(buffer);
}

void SequencePool::requestSong(std::size_t songIndex, bool now)
{
    if (now) {
        advanceToSong(songIndex);
    } else {
        queueSongSwitch(songIndex);
    }
}

void SequencePool::requestSequence(std::size_t sequenceIndex, bool now)
{
    if (now) {
        advanceToSequence(sequenceIndex);
    } else {
        queueSequenceSwitch(sequenceIndex);
    }
}

void SequencePool::processTick()
{
    if (songs_.empty()) {
        return;
    }

    Sequence& sequence = current();
    const bool wrapAtEnd = sequence.isLooping() && pendingSwitch_ == PendingSwitch::None;
    sequence.processTick(wrapAtEnd);

    if (sequence.position() >= sequence.lengthInTicks()) {
        if (pendingSwitch_ == PendingSwitch::Next) {
            advanceToNext();
        } else if (pendingSwitch_ == PendingSwitch::Previous) {
            advanceToPrevious();
        } else if (pendingSwitch_ == PendingSwitch::JumpToSequence) {
            advanceToSequence(pendingSequenceIndex_);
        } else if (pendingSwitch_ == PendingSwitch::JumpToSong) {
            advanceToSong(pendingSongIndex_);
        } else if (!sequence.isLooping()) {
            if (canAdvanceNext()) {
                advanceToNext();
            } else {
                notifyPlaybackStop();
            }
        }
    }
}

void SequencePool::releaseCurrentInMidiHeldNotes()
{
    if (!songs_.empty()) {
        current().releaseInMidiHeldNotes();
    }
}

void SequencePool::handleNoteOn(uint8_t channel, uint8_t note, uint8_t velocity)
{
    if (songs_.empty()) {
        midi_.sendNoteOn(channel, note, velocity);
        return;
    }

    Sequence& sequence = current();
    InMidiRules* rules = sequence.inMidiRules();
    if (rules != nullptr) {
        rules->processNoteOn(channel, note, velocity, sequence.inMidiRulesConfig(), midi_);
    } else {
        midi_.sendNoteOn(channel, note, velocity);
    }
}

void SequencePool::handleNoteOff(uint8_t channel, uint8_t note, uint8_t velocity)
{
    if (songs_.empty()) {
        midi_.sendNoteOff(channel, note, velocity);
        return;
    }

    Sequence& sequence = current();
    InMidiRules* rules = sequence.inMidiRules();
    if (rules != nullptr) {
        rules->processNoteOff(channel, note, velocity, sequence.inMidiRulesConfig(), midi_);
    } else {
        midi_.sendNoteOff(channel, note, velocity);
    }
}

void SequencePool::allNotesOff()
{
    for (Song& song : songs_) {
        song.allNotesOff();
    }
}

void SequencePool::setOnSequenceChanged(SequenceChangedCallback callback)
{
    onSequenceChanged_ = callback;
}

void SequencePool::setOnTrackMuteChanged(MuteChangedCallback callback)
{
    onTrackMuteChanged_ = callback;
    wireTrackMuteCallbacks();
}

void SequencePool::setOnTempoChanged(TempoChangedCallback callback)
{
    onTempoChanged_ = callback;
    wireTempoCallbacks();
}

void SequencePool::setOnPendingChanged(PendingChangedCallback callback) 
{
    onPendingChanged_ = callback;
}

void SequencePool::setOnPlaybackStop(PlaybackStopCallback callback)
{
    onPlaybackStop_ = callback;
}

void SequencePool::wireTrackMuteCallbacks()
{
    if (!onTrackMuteChanged_) {
        return;
    }

    for (Song& song : songs_) {
        for (std::size_t i = 0; i < song.size(); ++i) {
            song.sequence(i).setOnTrackMuteChanged(onTrackMuteChanged_);
        }
    }
}

void SequencePool::tempoChangedAdapter(uint8_t bpm)
{
    if (tempoCallbackTarget_ != nullptr) {
        tempoCallbackTarget_->handleCurrentTempoChanged(bpm);
    }
}

void SequencePool::handleCurrentTempoChanged(uint8_t bpm)
{
    uint8_t ccValue = 0;
    if (bpm > 60) {
        const unsigned adjusted = static_cast<unsigned>(bpm) - 60u;
        ccValue = adjusted > 127u ? 127u : static_cast<uint8_t>(adjusted);
    }

    midi_.sendControlChange(MidiChannel::kCommon, Common::kTempo_cc, ccValue);

    if (onTempoChanged_ != nullptr) {
        onTempoChanged_(bpm);
    }
}

void SequencePool::wireTempoCallbacks()
{
    for (Song& song : songs_) {
        for (std::size_t i = 0; i < song.size(); ++i) {
            song.sequence(i).setOnTempoChanged(tempoChangedAdapter);
        }
    }
}

void SequencePool::notifySequenceChanged()
{
#ifdef GIGASEQ_LOCAL
    logCurrentSequenceSwitch();
#endif
    if (onSequenceChanged_) {
        onSequenceChanged_();
    }
}

void SequencePool::notifyPlaybackStop()
{
    if (onPlaybackStop_) {
        onPlaybackStop_();
    }
}

void SequencePool::logCurrentSequenceSwitch()
{
    char buffer[192];
    std::snprintf(
        buffer,
        sizeof(buffer),
        "Switched to song %zu / %zu - sequence %zu / %zu - %s (%zu tracks, %u BPM)\n",
        currentSongIndex_ + 1,
        songs_.size(),
        currentSequenceIndex_ + 1,
        currentSong().size(),
        current().name(),
        current().trackCount(),
        current().getTempo());

    logger_.info(buffer);
}

void SequencePool::advanceToNext()
{
    if (!canAdvanceNext()) {
        logger_.info("Already on last sequence.\n");
        return;
    }

    releaseCurrentInMidiHeldNotes();
    current().allNotesOff();

    setPending(PendingSwitch::None);

    if (currentSequenceIndex_ + 1 < currentSong().size()) {
        ++currentSequenceIndex_;
    } else {
        ++currentSongIndex_;
        currentSequenceIndex_ = 0;
    }
    
    finalizeSequenceChange();
}

void SequencePool::sendProgramChange() {
    midi_.sendProgramChange(MidiChannel::kSampler, currentSong().programChange());
}

void SequencePool::advanceToPrevious()
{
    if (!canAdvancePrevious()) {
        logger_.info("Already on first sequence.\n");
        return;
    }

    releaseCurrentInMidiHeldNotes();
    current().allNotesOff();

    setPending(PendingSwitch::None);

    if (currentSequenceIndex_ > 0) {
        --currentSequenceIndex_;
    } else {
        --currentSongIndex_;
        currentSequenceIndex_ = currentSong().size() - 1;
    }
 
    finalizeSequenceChange();
}


void SequencePool::advanceToSequence(std::size_t sequenceIndex)
{
    if (currentSequenceIndex_ == sequenceIndex) {
        logger_.info("Already on this sequence.\n");
        return;
    }

    releaseCurrentInMidiHeldNotes();
    current().allNotesOff();

    setPending(PendingSwitch::None);

    currentSequenceIndex_ = sequenceIndex;

    finalizeSequenceChange();
}

void SequencePool::finalizeSequenceChange() {
    sendProgramChange();

    current().reset();
    notifySequenceChanged();
}

void SequencePool::advanceToSong(std::size_t songIndex)
{
    if (songIndex >= songs_.size() || songs_[songIndex].size() == 0) {
        logger_.info("Invalid song index.\n");
        return;
    }

    releaseCurrentInMidiHeldNotes();
    current().allNotesOff();

    setPending(PendingSwitch::None);

    currentSongIndex_ = songIndex;
    currentSequenceIndex_ = 0;

    finalizeSequenceChange();
}

SequencePool SequencePool::createDefault(MidiInOut& midi, Logger& logger)
{
    SequencePool pool(midi, logger);

    addLoveriotSong(pool);

    addTogetherSong(pool);
    addWaterSong(pool);
    addFallingSong(pool);
    addCloserSong(pool);
    addFantasySong(pool);
    addBibimbapSong(pool);
    addUandiSong(pool);
    addFriendshipSong(pool);
    addTiredSong(pool);

    return pool;
}
