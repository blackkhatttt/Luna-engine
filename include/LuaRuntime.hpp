#pragma once
#include <lua.hpp>
#include <string>
#include "LunaGraphics.hpp"

class LuaRuntime {
public:
    LuaRuntime();
    ~LuaRuntime();
    bool start(const std::string& source, LunaGraphics& graphics, std::string& error);
    void update(double dt);
    void draw();
private:
    lua_State* state_ = nullptr;
    void call(const char* name, int arguments = 0);
};
