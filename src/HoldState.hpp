#pragma once

#include <algorithm>
#include <vector>

namespace hold_jump {

using Key = int;
enum class Edge { Press, Repeat, Release };
enum class Action { PassThrough, Consume, PressJump, ExtendJump, ReleaseJump };

class HoldState final {
public:
    [[nodiscard]] Action handle(Key key, Edge edge, bool captureEnabled) {
        const auto held = std::ranges::find(held_, key, &HeldKey::key);
        if (held != held_.end()) {
            const auto owner = held->owner;
            if (edge != Edge::Release) {
                return owner == Owner::PassedThrough ? Action::PassThrough : Action::Consume;
            }
            held_.erase(held);
            if (owner == Owner::Captured) {
                return active() ? Action::Consume : Action::ReleaseJump;
            }
            return owner == Owner::Draining ? Action::Consume : Action::PassThrough;
        }

        if (edge != Edge::Press) {
            return Action::PassThrough;
        }

        // Preserve the vanilla input path until all previously passed keys are up.
        if (!captureEnabled || owns(Owner::PassedThrough)) {
            held_.push_back({key, Owner::PassedThrough});
            return Action::PassThrough;
        }

        const bool wasActive = active();
        held_.push_back({key, Owner::Captured});
        return wasActive ? Action::ExtendJump : Action::PressJump;
    }

    [[nodiscard]] bool tracks(Key key) const noexcept {
        return std::ranges::find(held_, key, &HeldKey::key) != held_.end();
    }

    [[nodiscard]] bool active() const noexcept {
        return owns(Owner::Captured);
    }

    // Drop the combined hold while keeping ownership of its physical keys until release.
    [[nodiscard]] bool cancel() noexcept {
        const bool wasActive = active();
        for (auto& held : held_) {
            if (held.owner == Owner::Captured) {
                held.owner = Owner::Draining;
            }
        }
        return wasActive;
    }

private:
    enum class Owner { PassedThrough, Captured, Draining };

    struct HeldKey {
        Key key;
        Owner owner;
    };

    [[nodiscard]] bool owns(Owner owner) const noexcept {
        return std::ranges::find(held_, owner, &HeldKey::owner) != held_.end();
    }

    std::vector<HeldKey> held_;
};

} // namespace hold_jump
