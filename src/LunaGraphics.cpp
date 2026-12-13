#include "LunaGraphics.hpp"
#include <algorithm>
#include <string>

LunaGraphics* LunaGraphics::active_ = nullptr;

LunaGraphics::LunaGraphics(SDL_Renderer* renderer) : renderer_(renderer) {}

static Uint8 channel(lua_State* L, int index, double fallback) {
    double v = luaL_optnumber(L, index, fallback);
    return static_cast<Uint8>(std::clamp(v, 0.0, 1.0) * 255.0);
}

void LunaGraphics::registerApi(lua_State* L) {
    active_ = this;
    lua_getglobal(L, "luna");
    if (!lua_istable(L, -1)) {
        lua_pop(L, 1);
        lua_newtable(L);
    }
    lua_newtable(L);
    lua_pushcfunction(L, clear); lua_setfield(L, -2, "clear");
    lua_pushcfunction(L, setColor); lua_setfield(L, -2, "setColor");
    lua_pushcfunction(L, rectangle); lua_setfield(L, -2, "rectangle");
    lua_setfield(L, -2, "graphics");
    lua_setglobal(L, "luna");
}

int LunaGraphics::clear(lua_State* L) {
    auto* self = active_;
    SDL_SetRenderDrawColor(self->renderer_, channel(L,1,0), channel(L,2,0), channel(L,3,0), channel(L,4,1));
    SDL_RenderClear(self->renderer_);
    return 0;
}

int LunaGraphics::setColor(lua_State* L) {
    SDL_SetRenderDrawColor(active_->renderer_, channel(L,1,1), channel(L,2,1), channel(L,3,1), channel(L,4,1));
    return 0;
}

int LunaGraphics::rectangle(lua_State* L) {
    const char* mode = luaL_checkstring(L, 1);
    SDL_FRect rect{
        static_cast<float>(luaL_checknumber(L, 2)),
        static_cast<float>(luaL_checknumber(L, 3)),
        static_cast<float>(luaL_checknumber(L, 4)),
        static_cast<float>(luaL_checknumber(L, 5))
    };
    if (std::string(mode) == "fill") SDL_RenderFillRectF(active_->renderer_, &rect);
    else SDL_RenderDrawRectF(active_->renderer_, &rect);
    return 0;
}
