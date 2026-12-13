# LUNA2D

**LUNA2D** is an Android-first 2D game runtime built with C++ and Lua 5.4. The short brand name is **LUNA**.

## Android runtime — early development

The Android app includes a native C++ runtime connected through JNI:
- Lua 5.4 is fetched from its official Git repository and compiled as a native static library.
- Android renders through `ANativeWindow`.
- The runtime can run the bundled demo or open an external `.luna` package.
- Lifecycle callbacks: `luna.load()`, `luna.update(dt)`, and `luna.draw()`.
- Initial drawing API: `luna.graphics.clear(r,g,b,a)`, `setColor(r,g,b,a)`, and `rectangle("fill", x,y,w,h)`.

## .luna package format

A `.luna` game is a ZIP archive renamed with the `.luna` extension. It must contain `main.lua` at its root. Lua modules can be placed in subfolders and loaded with `require`.

```text
MiJuego.luna
├── main.lua
├── scripts/
│   └── player.lua
└── assets/
    ├── player.png
    └── music.ogg
```

Use the **ABRIR JUEGO .LUNA** button to select a package through Android's document picker. The runtime extracts it into the app's private cache and checks entry paths, archive size, expanded size, and file count before loading it.

## Current limitations

- External packages can currently run Lua scripts, but the image, audio, font, keyboard, and touch APIs are not implemented.
- The current graphics API supports clearing the screen and filled rectangles.
- Package loading and the Android build still require a successful CI build and device testing.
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

## Build

Android debug APK builds are configured in GitHub Actions. Download the `LUNA2D-Android-debug` artifact from a successful run.

## License

See [LICENSE](LICENSE).
