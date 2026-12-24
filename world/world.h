#pragma once

#include "animal/animal.h"
#include <vector>
#include <memory>
#include <random>
#include <string>

class World {
private:
    int width_;
    int height_;
    int cntSteps_ = 0;
    std::vector<std::unique_ptr<Animal>> animals_;
    std::mt19937 rng_;

    void movePhase();
    void feedPhase();
    void agePhase();
    void reproducePhase();
    void deathPhase();

public:
    World(int width, int height, unsigned int seed = std::random_device{}());

    void addAnimal(std::unique_ptr<Animal> animal);
    void step();
    void renderConsole() const;
    void saveOutput(const std::string& filename) const;

    int getWidth() const { return width_; }
    int getHeight() const { return height_; }
    int getCntSteps() const { return cntSteps_; }
};
