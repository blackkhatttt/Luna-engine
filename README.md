# Luna Engine

**Luna Engine** is a small C++ and Lua game runtime, designed Android-first with a simple, code-first workflow inspired by LÖVE.

## Current status — 0.1.0 foundation

This repository currently contains:
- SDL2 window and event loop for desktop development.
- Embedded Lua 5.4 interpreter.
- Lifecycle callbacks: `luna.load()`, `luna.update(dt)`, and `luna.draw()`.
- Initial drawing API: `luna.graphics.clear()`, `setColor()`, and `rectangle()`.
- A HelloWorld sample.

**Not implemented yet:** Android APK wrapper, compressed `.luna` archive reading, image/audio APIs, and standalone game export. The current runner opens an extracted game folder. These are planned milestones, not working features yet.

## Build (desktop development)

Requirements: CMake 3.20+, a C++17 compiler, SDL2 development files, and Lua 5.4 development files.

```sh
cmake -S . -B build
cmake --build build --config Release
./build/luna examples/HelloWorld
```

On Windows, run `build\Release\luna.exe examples/HelloWorld`.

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

A `.luna` game will be a ZIP archive renamed with the `.luna` extension. It will contain all game scripts and assets, with `main.lua` at the archive root. It will **not** contain the Luna Engine source code.

Example package contents:

```
main.lua
scripts/
  player.lua
assets/
  icon.png
  music.ogg
```

The archive reader and resource-loading API are planned for a subsequent milestone.

## Roadmap

1. Stabilize the C++/Lua runtime and desktop test runner.
2. Add ZIP-backed `.luna` package loading.
3. Add graphics, input, audio, and filesystem APIs.
4. Add the Android app wrapper and GitHub Actions APK build.
5. Add standalone game export.

## License

See [LICENSE](LICENSE).
