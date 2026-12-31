<p align="center">
  <img src="logo.png" width="100" alt="Jump Hold wave icon">
</p>

# Jump Hold

Switch between jump keys without dropping a hold in Geometry Dash. The first key starts the jump. The last key you let go of ends it.

[**v1.1.2**](https://github.com/Titaniumses/Jump-Hold/releases/tag/v1.1.2) · Windows x64 · Geometry Dash 2.2091 · Geode 6.2.0

## Try it on a wave

With normal gravity, hold one jump key to climb. Press a second jump key, then let go of the first. The wave keeps climbing until you release the last key. Either key can start the hold. You can also use three or more jump keys.

![Wave climbing through a series of short dips before descending](docs/wave.png)

If all your jump keys come up, even briefly, the wave starts descending. A rapid trigger set to **0.1 mm** can make that gap easy to miss. Jump Hold adds no delay or grace period. You can still make a separate click by releasing all jump keys before pressing again.

## Install and configure

1. Close Geometry Dash and copy the Jump Hold `.geode` package into the game's `geode/mods` folder, replacing any previous version.
2. Launch the game and open **Settings → Keys**. Use your existing **Jump P1** and **Jump P2** keyboard bindings, or assign the keys you want there.
3. Open **Geode → Installed → Jump Hold → Settings**. **Enable Jump Hold** is on by default. Switch it off and save to restore the game's usual behavior. If you change the switch during a hold, the current hold finishes first.

Jump Hold works in single-player levels. It leaves two-player levels, menus, text entry and keyboard binding capture to the game. It handles keyboard input only.

## Physical presses and continuous holds

Jump Hold uses the active keyboard bindings resolved by Geometry Dash. The first press and final release go through the native keyboard handler, which maintains the held state. Each distinct additional key press goes into the game's input queue at the time it occurred. Auto-repeat and intermediate releases are filtered.

The expected result in Mega Hack is a green hold indicator throughout the handoff and a count that includes both physical presses. See the [in-game check](docs/testing.md) for what to verify.
[Test the handoff](docs/testing.md) · [Changelog](changelog.md) · [Project status](docs/status.md) · [Source repository](https://github.com/Titaniumses/Jump-Hold)

## Build and test

Use Visual Studio 2022 with the x64 C++ tools, CMake 3.25 or newer, Geode CLI 4.0.2 on `PATH`, and the Geode 6.2.0 SDK with its Windows libraries. In PowerShell, set the SDK path and run these commands from the repository root.

```powershell
$env:GEODE_SDK = 'C:\path\to\geode-sdk'
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DBUILD_TESTING=ON -DGEODE_DONT_USE_CCACHE=ON
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

The build places the `.geode` package in `build/` for manual installation. The [testing notes](docs/testing.md) describe what the two C++ tests cover and how to check the mod in Geometry Dash.

If MSVC 14.44 reports `C3615` in the SDK's `loader/include/Geode/utils/file.hpp`, the local build used a separate SDK copy with `constexpr` removed from the four affected `FileError` constructors.
