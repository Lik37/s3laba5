#include "factory.h"
#include <algorithm>

std::unique_ptr<Animal> AnimalFactory::create(Species species, int x, int y, int dir, int k) {
    switch (species) {
        case Species::BUNNY:
            return std::make_unique<Bunny>(x, y, dir, k);
        case Species::HUMAN:
            return std::make_unique<Human>(x, y, dir, k);
        case Species::BEAR:
            return std::make_unique<Bear>(x, y, dir, k);
        case Species::CROCODILE:
            return std::make_unique<Crocodile>(x, y, dir, k);
    }
    return nullptr;
}

std::unique_ptr<Animal> AnimalFactory::createRandomBunny(int width, int height, std::mt19937& rng) {
    int maxK = std::max(1, std::max(width, height));
    std::uniform_int_distribution<int> distX(0, width - 1);
    std::uniform_int_distribution<int> distY(0, height - 1);
    std::uniform_int_distribution<int> distDir(0, 3);
    std::uniform_int_distribution<int> distK(1, maxK);

    return std::make_unique<Bunny>(distX(rng), distY(rng), distDir(rng), distK(rng));
}

std::unique_ptr<Animal> AnimalFactory::createRandomPredator(int width, int height, std::mt19937& rng) {
    int maxK = std::max(1, std::max(width, height));
    std::uniform_int_distribution<int> distX(0, width - 1);
    std::uniform_int_distribution<int> distY(0, height - 1);
    std::uniform_int_distribution<int> distDir(0, 3);
    std::uniform_int_distribution<int> distK(1, maxK);
    std::uniform_int_distribution<int> distSpec(0, 2);

    Species predators[3] = {Species::HUMAN, Species::BEAR, Species::CROCODILE};
    
    return create(predators[distSpec(rng)], distX(rng), distY(rng), distDir(rng), distK(rng));
}
