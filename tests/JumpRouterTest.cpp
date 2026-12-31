#include "../src/JumpRouter.hpp"

#include <cstdlib>
#include <iostream>

using hold_jump::Edge;
using hold_jump::JumpRouter;
using hold_jump::Key;

void require(bool ok, char const* message) {
    if (!ok) {
        std::cerr << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}

int main() {
    constexpr Key nativeFirst = 10, nativeSecond = 20;
    for (Key a = 1; a <= 4; ++a) {
        for (Key b = 1; b <= 4; ++b) {
            if (a == b) continue;
            for (const int first : {nativeFirst, nativeSecond}) {
                for (const int second : {nativeFirst, nativeSecond}) {
                    for (const bool reverse : {false, true}) {
                        JumpRouter hold;
                        require(hold.route(a, first, Edge::Press, true) == first, "The first down reaches GD");
                        const auto overlap = hold.route(b, second, Edge::Press, true);
                        require(overlap && overlap->additionalPress && overlap->key == first, "A new physical down is counted without releasing the first");
                        require(!hold.route(b, second, Edge::Repeat, true), "Auto-repeat is not a new press");
                        require(!hold.route(reverse ? b : a, reverse ? second : first, Edge::Release, true), "First release does not end jump");
                        require(hold.active(), "Logical hold remains active after the handoff");
                        require(hold.route(reverse ? a : b, reverse ? first : second, Edge::Release, true) == first, "Release original native key");
                        require(!hold.active(), "Final release ends the native hold");
                    }
                }
            }
        }
    }

    JumpRouter hold;
    int downs = 0;
    for (Key key = 1; key <= 50; ++key) {
        const auto next = key % 2 + 1;
        if (hold.route(next, nativeFirst, Edge::Press, true)) ++downs;
        require(!hold.route(next, nativeFirst, Edge::Repeat, true), "No auto-repeat");
        if (key > 1) require(!hold.route(key % 2 ? 1 : 2, nativeFirst, Edge::Release, true), "No extra release");
    }
    require(downs == 50, "All 50 genuine presses pass through while jump stays held");
    require(hold.route(1, nativeFirst, Edge::Release, false) == nativeFirst, "Toggle while held still balances the down");

    JumpRouter router;
    require(router.route(1, nativeFirst, Edge::Press, false) == nativeFirst, "Disabled: first down");
    require(router.route(2, nativeSecond, Edge::Press, false) == nativeSecond, "Disabled: second down");
    require(router.route(1, nativeFirst, Edge::Release, false) == nativeFirst, "Disabled: first up");
    require(router.route(2, nativeSecond, Edge::Release, false) == nativeSecond, "Disabled: second up");
    require(router.route(1, nativeFirst, Edge::Press, true) == nativeFirst, "Start a new hold");
    const auto continued = router.route(2, nativeSecond, Edge::Press, true);
    require(continued && continued->additionalPress && continued->key == nativeFirst, "Second physical key belongs to the first jump");
    router.cancel();
    require(!router.route(1, nativeFirst, Edge::Release, true), "Drain old first release");
    require(router.route(3, nativeSecond, Edge::Press, true) == nativeSecond, "A new scene has its own hold");
    require(!router.route(2, nativeSecond, Edge::Release, true), "Ignore stale release");
    require(router.route(3, nativeSecond, Edge::Release, true) == nativeSecond, "The new scene finishes normally");
}
