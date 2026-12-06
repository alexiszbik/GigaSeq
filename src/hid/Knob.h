#pragma once

#include <Arduino.h>

class Knob {
public:
    explicit Knob(uint8_t pin, uint16_t changeThreshold = 16);

    void update();
    uint16_t getValue() const;
    bool getChanged();
    void clearChanged();

private:
    uint8_t pin_;
    uint16_t changeThreshold_;
    uint16_t filtered_ = 0;
    uint16_t publishedValue_ = 0;
    bool changed_ = false;
};