#include "world/world.h"
#include "factory/factory.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <string>
#include <random>

bool parsePredatorType(const std::string& token, Species& outSpecies) {
    if (token == "H" || token == "h") {
        outSpecies = Species::HUMAN;
        return true;
    }
    if (token == "B" || token == "b") {
        outSpecies = Species::BEAR;
        return true;
    }
    if (token == "C" || token == "c") {
        outSpecies = Species::CROCODILE;
        return true;
    }
    return false;
}

bool isValidAnimalParams(int x, int y, int d, int k, int n, int m) {
    return x >= 0 && x < n && y >= 0 && y < m && d >= 0 && d <= 3 && k > 0;
}

int main() {
    std::ifstream in("input.txt");
    if (!in.is_open()) {
        std::cerr << "Error: cannot open input.txt\n";
        return 1;
    }

    int n = 0;
    int m = 0;
    int t = 0;
    int r = 0;
    int w = 0;

    std::string line;
    if (!std::getline(in, line)) {
        std::cerr << "Error: input.txt is empty\n";
        return 1;
    }
    std::stringstream ss1(line);
    if (!(ss1 >> n >> m >> t) || n <= 0 || m <= 0 || t < 0) {
        std::cerr << "Error: invalid field dimensions or steps count\n";
        return 1;
    }

    if (!std::getline(in, line)) {
        std::cerr << "Error: missing animal counts line\n";
        return 1;
    }
    std::stringstream ss2(line);
    if (!(ss2 >> r >> w) || r < 0 || w < 0) {
        std::cerr << "Error: invalid animal counts\n";
        return 1;
    }

    std::random_device rd;
    unsigned int seed = rd();
    std::mt19937 rng(seed);

    World world(n, m, seed);

    for (int i = 0; i < r; ++i) {
        if (std::getline(in, line)) {
            std::stringstream ss(line);
            int x = 0;
            int y = 0;
            int d = 0;
            int k = 0;
            if (ss >> x >> y >> d >> k) {
                if (!isValidAnimalParams(x, y, d, k, n, m)) {
                    std::cerr << "Error: invalid bunny parameters at line " << (i + 3) << "\n";
                    return 1;
                }
                world.addAnimal(AnimalFactory::create(Species::BUNNY, x, y, d, k));
                continue;
            }
        }
        world.addAnimal(AnimalFactory::createRandomBunny(n, m, rng));
    }

    for (int i = 0; i < w; ++i) {
        if (std::getline(in, line)) {
            std::stringstream ss(line);
            int x = 0;
            int y = 0;
            int d = 0;
            int k = 0;
            if (ss >> x >> y >> d >> k) {
                if (!isValidAnimalParams(x, y, d, k, n, m)) {
                    std::cerr << "Error: invalid predator parameters at line " << (i + r + 3) << "\n";
                    return 1;
                }
                std::string typeToken;
                Species spec = Species::BEAR;
                if (ss >> typeToken) {
                    if (!parsePredatorType(typeToken, spec)) {
                        std::cerr << "Error: unknown predator type '" << typeToken << "' at line " << (i + r + 3) << "\n";
                        return 1;
                    }
                }
                world.addAnimal(AnimalFactory::create(spec, x, y, d, k));
                continue;
            }
        }
        world.addAnimal(AnimalFactory::createRandomPredator(n, m, rng));
    }

    world.renderConsole();
    for (int step = 0; step < t; ++step) {
        world.step();
        world.renderConsole();
    }

    world.saveOutput("output.txt");
    return 0;
}
