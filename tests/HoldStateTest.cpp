#include "../src/HoldState.hpp"

#include <cstdlib>
#include <iostream>
#include <string_view>

using hold_jump::Action;
using hold_jump::Edge;
using hold_jump::HoldState;
using hold_jump::Key;

constexpr Key First = 66;
constexpr Key Second = 78;
constexpr Key Third = 90;

void expect(bool passed, std::string_view message) {
    if (!passed) {
        std::cerr << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}

void checkOverlap(Key first, Key second, Key firstRelease, Key lastRelease) {
    HoldState state;
    expect(state.handle(first, Edge::Press, true) == Action::PressJump, "First press starts jump");
    expect(state.handle(first, Edge::Repeat, true) == Action::Consume, "Repeat does not start another jump");
    expect(state.handle(first, Edge::Press, true) == Action::Consume, "Duplicate press does not start another jump");
    expect(state.handle(second, Edge::Press, true) == Action::ExtendJump, "A distinct down extends the hold and reaches the dispatcher");
    expect(state.handle(firstRelease, Edge::Release, true) == Action::Consume, "First release leaves the hold intact");
    expect(state.active(), "One held key still owns the jump");
    expect(state.handle(lastRelease, Edge::Release, true) == Action::ReleaseJump, "Last release ends the jump");
    expect(!state.active(), "Jump is no longer active");
}

void checkPassThroughOwnership() {
    HoldState state;
    expect(state.handle(First, Edge::Press, false) == Action::PassThrough, "Outside gameplay the press passes to GD");
    expect(state.handle(First, Edge::Repeat, true) == Action::PassThrough, "A passed-through key stays on the vanilla path");
    expect(state.handle(Second, Edge::Press, true) == Action::PassThrough, "Do not start a modified hold while vanilla owns a key");
    expect(state.handle(First, Edge::Release, true) == Action::PassThrough, "Vanilla receives the release of its first key");
    expect(state.handle(Second, Edge::Release, true) == Action::PassThrough, "Vanilla receives the release of its second key");
    expect(state.handle(Second, Edge::Press, true) == Action::PressJump, "Capture resumes when both keys were released");
    expect(state.handle(Second, Edge::Release, false) == Action::ReleaseJump, "A captured key releases even when capture is disabled");
    expect(state.handle(First, Edge::Repeat, true) == Action::PassThrough, "An orphan repeat is not captured");
    expect(state.handle(First, Edge::Release, true) == Action::PassThrough, "An orphan release is not captured");
}

void checkThreeKeysAndSettingChange() {
    HoldState state;
    expect(state.handle(First, Edge::Press, true) == Action::PressJump, "First of three keys starts the hold");
    expect(state.handle(Second, Edge::Press, true) == Action::ExtendJump, "Second key joins the hold");
    expect(state.handle(Third, Edge::Press, true) == Action::ExtendJump, "Third key joins the hold");
    expect(state.tracks(Third), "The third key remains tracked after a bind change");
    expect(state.handle(Third, Edge::Repeat, false) == Action::Consume, "A removed key retains ownership until release");
    expect(state.handle(Second, Edge::Release, true) == Action::Consume, "Releasing the middle key preserves the hold");
    expect(!state.tracks(Second), "A released key's ownership is cleared");
    expect(state.handle(First, Edge::Release, true) == Action::Consume, "The removed key still holds jump");
    expect(state.handle(Third, Edge::Release, false) == Action::ReleaseJump, "The final release ends the hold after its bind is removed");
    expect(!state.tracks(Third) && !state.active(), "Ownership ends after the final release");
}

void checkCancellation() {
    HoldState state;
    expect(state.handle(First, Edge::Press, true) == Action::PressJump, "Jump begins before cancellation");
    expect(state.handle(Second, Edge::Press, true) == Action::ExtendJump, "Second key is captured before cancellation");
    expect(state.handle(Third, Edge::Press, true) == Action::ExtendJump, "The third key is also captured");
    expect(state.cancel(), "Cancelling an active hold requires one release");
    expect(!state.cancel(), "Repeated cancellation requires no release");
    expect(state.handle(First, Edge::Repeat, false) == Action::Consume, "A cancelled key still owns its repeats");
    expect(state.handle(First, Edge::Release, true) == Action::Consume, "A cancelled key does not release twice");
    expect(state.handle(First, Edge::Press, true) == Action::PressJump, "A fresh press starts a new hold");
    expect(state.handle(Second, Edge::Release, true) == Action::Consume, "An old release does not interrupt the new hold");
    expect(state.tracks(Third), "Cancellation retains physical ownership until the keys release");
    expect(state.handle(Third, Edge::Release, false) == Action::Consume, "A removed old key does not interrupt the new hold");
    expect(state.handle(First, Edge::Release, true) == Action::ReleaseJump, "New hold ends on its own final release");
}

int main() {
    checkOverlap(First, Second, First, Second);
    checkOverlap(First, Second, Second, First);
    checkOverlap(Second, First, First, Second);
    checkOverlap(Second, First, Second, First);
    checkPassThroughOwnership();
    checkThreeKeysAndSettingChange();
    checkCancellation();
}
