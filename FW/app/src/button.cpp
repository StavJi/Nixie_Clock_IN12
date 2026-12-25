#include "app/button.hpp"

#include "app/config.hpp"

namespace app {

void Button::update(bool contactClosed, uint32_t now) {
    pressed_ = false;
    longPressed_ = false;

    if (contactClosed != contact_) {
        contact_ = contactClosed;
        changedAt_ = now;
    }

    if (contact_ != down_ && now - changedAt_ >= config::kDebounceMs) {
        down_ = contact_;
        if (down_) {
            pressed_ = true;
            longReported_ = false;
            downSince_ = now;
        }
    }

    if (down_ && !longReported_ && now - downSince_ >= config::kLongPressMs) {
        longReported_ = true;
        longPressed_ = true;
    }
}

}  // namespace app
