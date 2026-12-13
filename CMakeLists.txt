cmake_minimum_required(VERSION 3.20)
project(LunaEngine VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SDL2 REQUIRED)
find_package(Lua 5.4 REQUIRED)

add_executable(luna
    src/main.cpp
    src/Engine.cpp
    src/LuaRuntime.cpp
    src/LunaGraphics.cpp
    src/Package.cpp
)

target_include_directories(luna PRIVATE include ${LUA_INCLUDE_DIR})
target_link_libraries(luna PRIVATE SDL2::SDL2 ${LUA_LIBRARIES})

if(WIN32)
    target_link_libraries(luna PRIVATE SDL2::SDL2main)
endif()
