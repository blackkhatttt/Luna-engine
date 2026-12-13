# Luna Engine

**Luna Engine** is a small C++ and Lua game runtime. It is designed for Android first and follows a simple, code-first workflow inspired by LÖVE.

## Current status

This repository contains the first runtime foundation:
- SDL2 window and event loop.
- Embedded Lua 5.4 interpreter.
- Lua callbacks: `luna.load()`, `luna.update(dt)`, and `luna.draw()`.
- Initial drawing API: `luna.graphics.clear()`, `setColor()`, and `rectangle()`.
- A documented `.luna` game-package format.

The current CMake target is a desktop development runner. The Android application wrapper and APK workflow are the next milestone; this repository does not claim to produce an Android APK yet.

## Build (desktop development)

Requirements: CMake 3.20+, a C++17 compiler, SDL2 development files, and Lua 5.4 development files.

```sh
cmake -S . -B build
cmake --build build --config Release
./build/luna examples/HelloWorld
```

On Windows, run `build\Release\luna.exe examples/HelloWorld`.

## Run a game

Pass either a game folder or a `.luna` archive:

```sh
luna examples/HelloWorld
luna MyGame.luna
```

A game must contain `main.lua` at its root.

## Game lifecycle

```lua
function luna.load()
    -- Initialize the game.
end

function luna.update(dt)
    -- Update game state. dt is elapsed seconds.
end

function luna.draw()
    luna.graphics.clear(0.08, 0.09, 0.14, 1)
    luna.graphics.setColor(0.35, 0.8, 1, 1)
    luna.graphics.rectangle("fill", 80, 80, 240, 100)
end
```

## .luna package

A `.luna` file is a ZIP archive renamed with the `.luna` extension. Put `main.lua` and every game source/resource file at the archive root or in subfolders. Do not include the Luna Engine source code.

Example:
```
MyGame/
  main.lua
  scripts/
    player.lua
  assets/
    icon.png
    music.ogg
```

Create a ZIP from the *contents* of `MyGame`, then rename the ZIP to `MyGame.luna`. The package reader in this first foundation supports Lua source loading from the archive; resource APIs will be added in later versions.

## License

See [LICENSE](LICENSE).
