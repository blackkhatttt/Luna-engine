#pragma once
#include <SDL.h>
#include <lua.hpp>

class LunaGraphics {
public:
    explicit LunaGraphics(SDL_Renderer* renderer);
    void registerApi(lua_State* state);
private:
    SDL_Renderer* renderer_;
    static LunaGraphics* active_;
    static int clear(lua_State* state);
    static int setColor(lua_State* state);
    static int rectangle(lua_State* state);
};
