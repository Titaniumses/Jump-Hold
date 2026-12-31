# Project status

This is a Windows test build. Its C++ implementation and icon were produced with generative AI. The mod itself uses local keyboard events and has no AI service at runtime.

[Geode Index rules](https://docs.geode-sdk.org/mods/guidelines/) reject mods whose code is entirely or mostly AI-generated. This implementation falls into that category. The Windows package is available for manual installation from [GitHub Releases](https://github.com/Titaniumses/Jump-Hold/releases).

The references for the input behavior were the [Custom Keybinds 2.2.2 discussion](https://github.com/geode-sdk/CustomKeybinds/issues/154), the [Geode keyboard event path](https://github.com/geode-sdk/geode/blob/v6.2.0/loader/src/platform/windows/input.cpp), and the [game's keyboard dispatcher](https://github.com/geode-sdk/bindings/blob/main/bindings/2.2091/inline/CCKeyboardDispatcher.cpp). Jump Hold implements its own key tracking.
