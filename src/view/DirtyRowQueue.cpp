#include "DirtyRowQueue.h"

#include "../platform/CriticalSection.h"

void DirtyRowQueue::push(int16_t y1, int16_t y2) {
    CriticalSection cs;

    for (uint8_t i = 0; i < count_; ++i) {
        Range& range = ranges_[i];
        if (y1 <= range.y2 + 1 && y2 >= range.y1 - 1) {
            if (y1 < range.y1) range.y1 = y1;
            if (y2 > range.y2) range.y2 = y2;
            return;
        }
    }

    if (count_ < kCapacity) {
        ranges_[count_++] = {y1, y2};
        return;
    }

    // Full: widen the last range rather than dropping the update.
    Range& last = ranges_[kCapacity - 1];
    if (y1 < last.y1) last.y1 = y1;
    if (y2 > last.y2) last.y2 = y2;
}

bool DirtyRowQueue::pop(int16_t& y1, int16_t& y2) {
    CriticalSection cs;

    if (count_ == 0) {
        return false;
    }

    --count_;
    y1 = ranges_[count_].y1;
    y2 = ranges_[count_].y2;
    return true;
}

bool DirtyRowQueue::isEmpty() const {
    return count_ == 0;
}
