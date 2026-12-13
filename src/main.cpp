#include "Engine.hpp"
#include <iostream>

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cout << "Luna Engine 0.1.0\nUsage: luna <game-folder|game.luna>\n";
        return 0;
    }
    Engine engine;
    return engine.run(argv[1]);
}
