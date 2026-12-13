#pragma once
#include <string>
#include <vector>

struct GameSource {
    std::string mainScript;
    std::string root;
};

class Package {
public:
    static bool load(const std::string& path, GameSource& out, std::string& error);
};
