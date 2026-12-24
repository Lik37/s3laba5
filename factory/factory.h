#pragma once

#include "animal/animal.h"
#include "animal/species.h"
#include <memory>
#include <random>

class AnimalFactory {
public:
    static std::unique_ptr<Animal> create(Species species, int x, int y, int dir, int k);
    static std::unique_ptr<Animal> createRandomBunny(int width, int height, std::mt19937& rng);
    static std::unique_ptr<Animal> createRandomPredator(int width, int height, std::mt19937& rng);
};
