#include "Knob.h"

namespace {

uint16_t magnitudeDiff(uint16_t a, uint16_t b) {
    return a > b ? a - b : b - a;
}

}  // namespace

Knob::Knob(uint8_t pin, uint16_t changeThreshold)
    : pin_(pin), changeThreshold_(changeThreshold) {
    const uint16_t raw = analogRead(pin_);
    filtered_ = raw;
    publishedValue_ = raw;
}

void Knob::update() {
    const uint16_t raw = analogRead(pin_);
    //Règle : garder le même diviseur partout : `(filtered_ * (N-1) + raw) / N`.
    filtered_ = static_cast<uint16_t>((static_cast<uint32_t>(filtered_) * 3 + raw) / 4);

    if (magnitudeDiff(filtered_, publishedValue_) >= changeThreshold_) {
        publishedValue_ = filtered_;
        changed_ = true;
    }
}

uint16_t Knob::getValue() const {
    return publishedValue_;
}

bool Knob::getChanged() {
    return changed_;
}

void Knob::clearChanged() {
    changed_ = false;
}