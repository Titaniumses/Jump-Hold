#pragma once

#include "HoldState.hpp"
#include <optional>
#include <utility>

namespace hold_jump {

// GD associates the pressed actions with the original key code, even when
// the bindings or modifiers change during the hold.
class JumpRouter final {
public:
    [[nodiscard]] std::optional<Key> route(Key physical, Edge edge, bool enabled) {
        switch (state_.handle(physical, edge, enabled)) {
            case Action::PassThrough:
                return physical;
            case Action::Consume:
                return std::nullopt;
            case Action::PressJump:
                initialKey_ = physical;
                return physical;
            case Action::ReleaseJump:
                return std::exchange(initialKey_, std::nullopt);
        }
        return std::nullopt;
    }

    [[nodiscard]] bool tracks(Key key) const noexcept { return state_.tracks(key); }
    [[nodiscard]] bool active() const noexcept { return state_.active(); }

    void cancel() noexcept {
        (void)state_.cancel();
        initialKey_.reset();
    }

private:
    HoldState state_;
    std::optional<Key> initialKey_;
};

} // namespace hold_jump
