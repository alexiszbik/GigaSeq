#pragma once

#include "ViewAction.h"

#include <cstdint>

namespace GigaSeq
{
    // Ring buffer of pending draw actions. push() may run in the clock ISR,
    // pop() runs in the main loop; both are guarded by a critical section.
    class ViewActionQueue
    {
    public:
        // When full, the oldest action is dropped to make room.
        void push(const ViewAction &action);
        bool pop(ViewAction &action);

    private:
        static constexpr uint8_t kCapacity = 32;

        ViewAction items_[kCapacity];
        uint8_t head_ = 0;
        uint8_t tail_ = 0;
        uint8_t count_ = 0;
    };

} // namespace GigaSeq
