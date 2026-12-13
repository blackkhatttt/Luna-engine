#include "Package.hpp"
#include <filesystem>
#include <fstream>
#include <sstream>

bool Package::load(const std::string& path, GameSource& out, std::string& error) {
    namespace fs = std::filesystem;
    fs::path input(path);
    if (!fs::exists(input)) {
        error = "Game path does not exist: " + path;
        return false;
    }
    if (!fs::is_directory(input)) {
        error = "ZIP-based .luna archive loading is not enabled in this foundation yet. Open an extracted game folder containing main.lua.";
        return false;
    }
    fs::path mainFile = input / "main.lua";
    if (!fs::exists(mainFile)) {
        error = "main.lua was not found at the game root.";
        return false;
    }
    std::ifstream file(mainFile, std::ios::binary);
    if (!file) {
        error = "Could not open main.lua.";
        return false;
    }
    std::ostringstream buffer;
    buffer << file.rdbuf();
    out.mainScript = buffer.str();
    out.root = fs::absolute(input).string();
    return true;
}
