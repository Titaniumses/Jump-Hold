# Changelog

## v1.1.4

- Fix a crash when Geometry Dash exits with a jump hold still tracked. Jump Hold identifies each level without retaining it during shutdown.

## v1.1.3

- Shortened the wave arrow's tail so it clears the left edge of the icon.
- Expanded the README comparison to explain how overlapping presses affect wave control and the CPS counter.

## v1.1.2

- Return to the keyboard event path after an access violation in the experimental 1.1.1 action hook. Version 1.1.1 was kept local.
- Keep the first press and last release on the native keyboard path. Queue additional physical presses without adding any releases between them.
- Use general jump bindings throughout the mod description and documentation.

## v1.1.0

- Renamed the mod to **Jump Hold** and added a wave icon.
- Detect the current **Jump P1** and **Jump P2** keyboard bindings, including level overrides.
- Support three or more overlapping jump keys.
- Use the native keyboard dispatcher so Geometry Dash can track presses and releases.
- Added **Enable Jump Hold** in Geode settings. A change during a hold takes effect on the next hold.

## v1.0.0

- Combined a fixed pair of overlapping jump keys into one continuous hold in single-player levels.
