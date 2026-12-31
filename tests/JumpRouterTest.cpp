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
    // The native dispatcher must see an up for the first key, even when
    // that physical key was released earlier. This is what keeps CPS held.
    for (Key a = 1; a <= 4; ++a) {
        for (Key b = 1; b <= 4; ++b) {
            if (a == b) continue;
            for (const bool reverse : {false, true}) {
                JumpRouter hold;
                require(hold.route(a, Edge::Press, true) == a, "First down must reach GD");
                require(!hold.route(b, Edge::Press, true), "Do not double-count");
                require(!hold.route(reverse ? b : a, Edge::Release, true), "Hold on the first release");
                require(!hold.route(reverse ? a : b, Edge::Repeat, true), "Ignore auto-repeat");
                require(hold.route(reverse ? a : b, Edge::Release, true) == a, "Match the original key");
                require(!hold.active(), "Finish the native hold");
            }
        }
    }

    JumpRouter router;
    require(router.route(1, Edge::Press, true) == 1, "Start a hold");
    require(!router.route(2, Edge::Press, true), "Extend first hold");
    require(!router.route(1, Edge::Release, false), "Toggle does not split a hold");
    require(!router.route(1, Edge::Press, true), "Re-press the logical key before final release");
    require(!router.route(1, Edge::Release, false), "Still held by key 2");
    require(router.route(2, Edge::Release, false) == 1, "Release after toggle");
    require(router.route(1, Edge::Press, false) == 1, "Disabled sends first down");
    require(router.route(2, Edge::Press, false) == 2, "Disabled sends second down");
    require(router.route(1, Edge::Release, false) == 1, "Disabled sends first up");
    require(router.route(2, Edge::Release, false) == 2, "Disabled sends second up");

    require(router.route(1, Edge::Press, true) == 1, "Start another hold");
    require(!router.route(2, Edge::Press, true), "Extend another hold");
    router.cancel();
    require(!router.route(1, Edge::Release, true), "Drain old first release");
    require(router.route(3, Edge::Press, true) == 3, "New scene owns its hold");
    require(!router.route(2, Edge::Release, true), "Ignore stale release");
    require(router.route(3, Edge::Release, true) == 3, "New scene finishes normally");
}
