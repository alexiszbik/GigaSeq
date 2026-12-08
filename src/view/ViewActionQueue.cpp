#include "ViewActionQueue.h"

#include "../platform/CriticalSection.h"

namespace GigaSeq
{
    namespace
    {
        void advance(uint8_t &index, uint8_t capacity)
        {
            ++index;
            if (index >= capacity) index = 0;
        }
    }

    void ViewActionQueue::push(const ViewAction &action)
    {
        CriticalSection cs;
        if (count_ >= kCapacity)
        {
            advance(tail_, kCapacity);
            --count_;
        }
        items_[head_] = action;
        advance(head_, kCapacity);
        ++count_;
    }

    bool ViewActionQueue::pop(ViewAction &action)
    {
        CriticalSection cs;
        if (count_ == 0)
        {
            return false;
        }
        action = items_[tail_];
        advance(tail_, kCapacity);
        --count_;
        return true;
    }

} // namespace GigaSeq
