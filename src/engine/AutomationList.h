#pragma once

#include "Tick.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

// Linear interpolation between startValue and endValue.
// Works with any automation type having startTick, endTick, startValue and endValue.
template<typename T>
inline auto automationValueAt(const T& automation, tick_t position) noexcept -> decltype(T::startValue)
{
    if (automation.startTick >= automation.endTick) {
        return automation.endValue;
    }

    const tick_t duration = automation.endTick - automation.startTick;
    const tick_t delta = position - automation.startTick;
    const int range = static_cast<int>(automation.endValue) - automation.startValue;

    return static_cast<decltype(T::startValue)>(
        automation.startValue + range * static_cast<int>(delta) / static_cast<int>(duration));
}

// Shared by control change and pitch bend automations.
// Only calls the handler when the value has changed since the last one sent.
template<typename T>
class AutomationList
{
public:
    void add(const T& automation)
    {
        if (automation.startTick > automation.endTick) {
            return;
        }

        automations_.push_back(automation);
        lastSent_.push_back(kNotSent);
    }

    void reset()
    {
        std::fill(lastSent_.begin(), lastSent_.end(), kNotSent);
    }

    template<typename Handler>
    void process(tick_t position, bool loopWrap, Handler&& onValue)
    {
        if (loopWrap) {
            reset();
        }

        for (std::size_t i = 0; i < automations_.size(); ++i) {
            const T& automation = automations_[i];

            if (position < automation.startTick || position > automation.endTick) {
                continue;
            }

            const auto value = automationValueAt(automation, position);
            if (lastSent_[i] == value) {
                continue;
            }

            onValue(automation, value);
            lastSent_[i] = value;
        }
    }

private:
    // Never a real value: CC are 7 bits and pitch bends are 14 bits.
    enum : uint16_t { kNotSent = UINT16_MAX };

    std::vector<T> automations_;
    std::vector<uint16_t> lastSent_;
};
