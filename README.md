<p align="center">
  <img src="logo.png" width="100" alt="Jump Hold wave icon">
</p>

# Jump Hold

Switch between jump keys without dropping a hold in Geometry Dash. The first key starts the jump. The last key you let go of ends it.

[**v1.1.0**](https://github.com/Titaniumses/Jump-Hold/releases/tag/v1.1.0) · Windows x64 · Geometry Dash 2.2091 · Geode 6.2.0

## Try it on a wave

With normal gravity, hold **B** until the wave climbs. Press **N** while still holding **B**, then release **B**. The wave keeps climbing until you release **N**. You can start with either key and overlap as many jump keys as you like.

![Wave path during a handoff between jump keys](docs/wave.png)

If you release **B** before pressing **N**, the game receives a release followed by a fresh press. Even with a rapid trigger set to **0.1 mm**, the deciding factor is whether the key presses overlap. Jump Hold adds no grace period, so a real gap still gives you a separate click.

## Install and configure

1. Close Geometry Dash and copy `codex.bn-jump-hold.geode` into the game's `geode/mods` folder. If you're upgrading from v1.0.0, replace the previous package.
2. Launch the game and open **Settings → Keys**. Use your existing **Jump P1** and **Jump P2** keyboard bindings, or assign the keys you want there.
3. Open **Geode → Installed → Jump Hold → Settings**. **Enable Jump Hold** is on by default. Switch it off and save to restore the game's usual behavior. If you change the switch during a hold, the current hold finishes first.

Jump Hold works in single-player levels. It leaves two-player levels, menus, text entry and keyboard binding capture to the game. It handles keyboard input only.

## How it works

The mod reads the active jump actions from the game's keybind manager, including level overrides. Geode forwards the first key press to the normal keyboard dispatcher. Jump Hold consumes overlapping presses, auto-repeat events and intermediate releases. When the last physical key comes up, the dispatcher receives a release for the key that began the hold. The original press and final release keep their event timestamps.

That matching pair lets the game track one continuous hold through its ordinary keyboard state. The first in-game test confirmed that the Mega Hack hold indicator turns green again. The numeric CPS count still needs attention in this build. See [testing notes](docs/testing.md).

[Test the handoff](docs/testing.md) · [Changelog](changelog.md) · [Project status](docs/status.md)

## Build and test

Use Visual Studio 2022 with the x64 C++ tools, CMake 3.25 or newer, Geode CLI 4.0.2 on `PATH`, and the Geode 6.2.0 SDK with its Windows libraries. In PowerShell, set the SDK path and run these commands from the repository root.

```powershell
$env:GEODE_SDK = 'C:\path\to\geode-sdk'
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DBUILD_TESTING=ON -DGEODE_DONT_USE_CCACHE=ON
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

The build produces `build/codex.bn-jump-hold.geode`. Installation is manual. The two test executables cover key order, overlapping holds, repeats, binding changes, switching the mod off, and releases left over from a previous level.

If MSVC 14.44 reports `C3615` in the SDK's `loader/include/Geode/utils/file.hpp`, the local build used a separate SDK copy with `constexpr` removed from the four affected `FileError` constructors.
