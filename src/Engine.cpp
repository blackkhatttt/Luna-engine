#include "Engine.hpp"
#include "Package.hpp"
#include "LuaRuntime.hpp"
#include <SDL.h>
#include <iostream>

int Engine::run(const std::string& gamePath) {
    GameSource game;
    std::string error;
    if (!Package::load(gamePath, game, error)) {
        std::cerr << "Luna: " << error << "\n";
        return 1;
    }
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) != 0) {
        std::cerr << "SDL: " << SDL_GetError() << "\n";
        return 1;
    }
    SDL_Window* window = SDL_CreateWindow("Luna Engine", SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED, 960, 540, SDL_WINDOW_SHOWN);
    if (!window) {
        std::cerr << "SDL: " << SDL_GetError() << "\n";
        SDL_Quit();
        return 1;
    }
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer) renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
    if (!renderer) {
        std::cerr << "SDL: " << SDL_GetError() << "\n";
        SDL_DestroyWindow(window); SDL_Quit(); return 1;
    }

    LunaGraphics graphics(renderer);
    LuaRuntime lua;
    if (!lua.start(game.mainScript, graphics, error)) {
        std::cerr << "Lua: " << error << "\n";
        SDL_DestroyRenderer(renderer); SDL_DestroyWindow(window); SDL_Quit(); return 1;
    }

    bool running = true;
    Uint64 previous = SDL_GetPerformanceCounter();
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) if (event.type == SDL_QUIT) running = false;
        Uint64 now = SDL_GetPerformanceCounter();
        double dt = static_cast<double>(now - previous) / SDL_GetPerformanceFrequency();
        previous = now;
        lua.update(dt);
        lua.draw();
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
