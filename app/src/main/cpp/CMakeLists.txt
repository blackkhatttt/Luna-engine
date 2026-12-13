cmake_minimum_required(VERSION 3.22.1)
project(luna_runtime LANGUAGES C CXX)
set(CMAKE_C_STANDARD 99)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(lua
  GIT_REPOSITORY https://github.com/lua/lua.git
  GIT_TAG v5.4.8
  GIT_SHALLOW TRUE)
FetchContent_GetProperties(lua)
if(NOT lua_POPULATED)
  FetchContent_Populate(lua)
endif()

if(EXISTS "${lua_SOURCE_DIR}/src/lua.h")
  set(LUA_DIR "${lua_SOURCE_DIR}/src")
else()
  set(LUA_DIR "${lua_SOURCE_DIR}")
endif()
file(GLOB LUA_SOURCES CONFIGURE_DEPENDS "${LUA_DIR}/*.c")
list(FILTER LUA_SOURCES EXCLUDE REGEX "/(lua|luac|onelua)[.]c$")
if(NOT LUA_SOURCES)
  message(FATAL_ERROR "Lua 5.4 sources were not found in ${LUA_DIR}")
endif()
add_library(lua_static STATIC ${LUA_SOURCES})
target_include_directories(lua_static PUBLIC "${LUA_DIR}")

add_library(luna_runtime SHARED luna_jni.cpp)
target_include_directories(luna_runtime PRIVATE "${LUA_DIR}")
target_link_libraries(luna_runtime PRIVATE lua_static android log)
