#include "LuaRuntime.hpp"

LuaRuntime::LuaRuntime() : state_(luaL_newstate()) {
    if (state_) luaL_openlibs(state_);
}

LuaRuntime::~LuaRuntime() {
    if (state_) lua_close(state_);
}

bool LuaRuntime::start(const std::string& source, LunaGraphics& graphics, std::string& error) {
    if (!state_) { error = "Could not create Lua state."; return false; }
    graphics.registerApi(state_);
    if (luaL_loadbuffer(state_, source.data(), source.size(), "main.lua") != LUA_OK ||
        lua_pcall(state_, 0, 0, 0) != LUA_OK) {
        error = lua_tostring(state_, -1) ? lua_tostring(state_, -1) : "Unknown Lua error.";
        lua_pop(state_, 1);
        return false;
    }
    lua_getglobal(state_, "luna");
    if (!lua_istable(state_, -1)) lua_newtable(state_);
    lua_setglobal(state_, "luna");
    call("load");
    return true;
}

void LuaRuntime::call(const char* name, int arguments) {
    lua_getglobal(state_, "luna");
    if (!lua_istable(state_, -1)) { lua_pop(state_, 1); return; }
    lua_getfield(state_, -1, name);
    lua_remove(state_, -2);
    if (!lua_isfunction(state_, -1)) { lua_pop(state_, 1); return; }
    if (arguments == 1) {
        // dt is pushed by update() before this helper is called.
    }
    if (lua_pcall(state_, arguments, 0, 0) != LUA_OK) lua_pop(state_, 1);
}

void LuaRuntime::update(double dt) {
    lua_getglobal(state_, "luna");
    if (!lua_istable(state_, -1)) { lua_pop(state_, 1); return; }
    lua_getfield(state_, -1, "update");
    lua_remove(state_, -2);
    if (!lua_isfunction(state_, -1)) { lua_pop(state_, 1); return; }
    lua_pushnumber(state_, dt);
    if (lua_pcall(state_, 1, 0, 0) != LUA_OK) lua_pop(state_, 1);
}

void LuaRuntime::draw() { call("draw"); }
