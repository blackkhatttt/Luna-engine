# LUNA2D

**LUNA2D** is an Android-first 2D game runtime built with C++ and Lua 5.4. The short brand name is **LUNA**.

## Android runtime — early development

The Android app now has a native C++ runtime connected through JNI:
- Lua 5.4 is fetched and compiled as a native static library during the Android build.
- Android renders through `ANativeWindow`.
- The runtime loads the bundled `app/src/main/assets/main.lua`.
- Lifecycle callbacks: `luna.load()`, `luna.update(dt)`, and `luna.draw()`.
- Initial drawing API: `luna.graphics.clear(r,g,b,a)`, `setColor(r,g,b,a)`, and `rectangle("fill", x,y,w,h)`.
- A small animated Lua demo is included.

This is an early runtime integration, not a verified release. The Android build has not yet been confirmed by a successful CI run.

## Current limitations

- The Android build currently runs the bundled demo script; selecting external games is not implemented yet.
- ZIP-backed `.luna` package loading is not implemented.
- Image, audio, font, keyboard, and touch input APIs are not implemented.
- Desktop SDL2 runner remains a separate development target.

## Game lifecycle

```lua
function luna.load()
    x = 80
end

function luna.update(dt)
    x = x + 35 * dt
end

function luna.draw()
    luna.graphics.clear(0.08, 0.09, 0.14, 1)
    luna.graphics.setColor(0.35, 0.8, 1, 1)
    luna.graphics.rectangle("fill", x, 80, 240, 100)
end
```

## Planned .luna package format

A `.luna` game will be a ZIP archive renamed with the `.luna` extension. It will contain game scripts and assets, with `main.lua` at the archive root. It will **not** contain the engine source code.

```text
MiJuego.luna
├── main.lua
├── scripts/
│   └── player.lua
└── assets/
    ├── player.png
    └── music.ogg
```

## Build

Android debug APK builds are configured in GitHub Actions. Open the Actions tab and download the `LUNA2D-Android-debug` artifact after a successful run.

## Roadmap

1. Validate and stabilize the Android C++/Lua runtime.
2. Add ZIP-backed `.luna` package loading and a game file picker.
3. Add drawing primitives, images, text, touch input, and audio.
4. Add desktop runtime parity and standalone game export.

## License

See [LICENSE](LICENSE).
