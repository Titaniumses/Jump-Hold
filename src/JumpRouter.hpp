#pragma once

#include "HoldState.hpp"
#include <optional>
#include <utility>

namespace hold_jump {

// Track physical keys separately from the key sent to the native dispatcher.
// Distinguish an additional physical down from a native press or release.
class JumpRouter final {
public:
    struct RoutedInput {
        Key key;
        bool additionalPress = false;

        bool operator==(Key expected) const noexcept {
            return key == expected && !additionalPress;
        }
    };

    [[nodiscard]] std::optional<RoutedInput> route(Key physical, Key nativeKey, Edge edge, bool enabled) {
        switch (state_.handle(physical, edge, enabled)) {
            case Action::PassThrough:
                return RoutedInput{nativeKey};
            case Action::Consume:
                return std::nullopt;
            case Action::PressJump:
                initialKey_ = nativeKey;
                return RoutedInput{*initialKey_};
            case Action::ExtendJump:
                return RoutedInput{*initialKey_, true};
            case Action::ReleaseJump:
                return RoutedInput{*std::exchange(initialKey_, std::nullopt)};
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
