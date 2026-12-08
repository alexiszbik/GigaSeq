#include "Switch.h"

Switch::Switch(byte pin) : pin_(pin) {
    pinMode(pin_, INPUT_PULLUP);
}

bool Switch::isPushed() {
    if (debounce()) {
        if (getState()) {
            return true;
        }
    }
    return false;
}

bool Switch::debounce() {
    const bool currentState = digitalRead(pin_) == HIGH;

    // flags_ starts low. An idle pull-up reads high, so the first sample would
    // look like a press. Store that level and wait for a real edge.
    if ((flags_ & FLAG_READY) == 0) {
        flags_ = (currentState ? FLAG_STATE : 0) | FLAG_READY;
        return false;
    }

    const bool previousState = flags_ & FLAG_STATE;
    if (currentState != previousState) {
        flags_ = (currentState ? FLAG_STATE : 0) | FLAG_STATE_CHANGED | FLAG_READY;
    }

    return flags_ & FLAG_STATE_CHANGED;
}

bool Switch::getState() {
    const bool state = flags_ & FLAG_STATE;
    flags_ &= FLAG_STATE | FLAG_READY;
    return state;
}
