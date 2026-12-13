cmake_minimum_required(VERSION 3.22.1)
project(luna_runtime LANGUAGES C CXX)
set(CMAKE_C_STANDARD 99)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(lua
  URL https://www.lua.org/ftp/lua-5.4.8.tar.gz
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
FetchContent_GetProperties(lua)
if(NOT lua_POPULATED)
  FetchContent_Populate(lua)
endif()

set(LUA_DIR ${lua_SOURCE_DIR})
file(GLOB LUA_SOURCES CONFIGURE_DEPENDS "${LUA_DIR}/src/*.c")
list(FILTER LUA_SOURCES EXCLUDE REGEX "/(lua|luac|onelua)[.]c$")
add_library(lua_static STATIC ${LUA_SOURCES})
target_include_directories(lua_static PUBLIC "${LUA_DIR}/src")
target_compile_definitions(lua_static PRIVATE LUA_USE_POSIX)

add_library(luna_runtime SHARED luna_jni.cpp)
target_include_directories(luna_runtime PRIVATE "${LUA_DIR}/src")
target_link_libraries(luna_runtime PRIVATE lua_static android log dl m)
