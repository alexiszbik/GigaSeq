#pragma once

#include <cstdint>

// Small fixed-size set of raw framebuffer row ranges waiting to be blitted.
// Shared between the main loop (producer) and the display refresh thread
// (consumer); every access is guarded by a critical section.
class DirtyRowQueue {
public:
    void push(int16_t y1, int16_t y2);
    bool pop(int16_t& y1, int16_t& y2);
    bool isEmpty() const;

private:
    struct Range {
        int16_t y1;
        int16_t y2;
    };

    static constexpr uint8_t kCapacity = 16;

    Range ranges_[kCapacity] = {};
    volatile uint8_t count_ = 0;
};
