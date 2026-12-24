#include "world.h"
#include <iostream>
#include <fstream>

World::World(int width, int height, unsigned int seed)
    : width_(width), height_(height), rng_(seed) {}

void World::addAnimal(std::unique_ptr<Animal> animal) {
    if (animal) {
        animals_.push_back(std::move(animal));
    }
}

void World::step() {
    ++cntSteps_;
    movePhase();
    feedPhase();
    agePhase();
    reproducePhase();
    deathPhase();
}

void World::movePhase() {
    for (auto& animal : animals_) {
        if (animal->isAlive()) {
            animal->move(width_, height_);
        }
    }
}

void World::feedPhase() {
    std::uniform_int_distribution<int> coin(0, 1);

    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            std::vector<Animal*> predators;
            std::vector<Animal*> bunnies;

            for (auto& animal : animals_) {
                if (!animal->isAlive()) {
                    continue;
                }
                if (animal->getX() == x && animal->getY() == y) {
                    if (animal->isPredator()) {
                        predators.push_back(animal.get());
                    } else {
                        bunnies.push_back(animal.get());
                    }
                }
            }

            for (size_t i = 0; i < predators.size(); ++i) {
                if (!predators[i]->isAlive()) {
                    continue;
                }
                for (size_t j = i + 1; j < predators.size(); ++j) {
                    if (!predators[j]->isAlive()) {
                        continue;
                    }
                    if (predators[i]->getSpecies() != predators[j]->getSpecies()) {
                        if (coin(rng_) == 1) {
                            if (coin(rng_) == 0) {
                                predators[j]->kill();
                            } else {
                                predators[i]->kill();
                                break;
                            }
                        }
                    }
                }
            }

            if (!bunnies.empty()) {
                for (Animal* pred : predators) {
                    if (pred->isAlive()) {
                        pred->addSatiety(static_cast<int>(bunnies.size()));
                        for (Animal* bunny : bunnies) {
                            bunny->kill();
                        }
                        break;
                    }
                }
            }
        }
    }
}

void World::agePhase() {
    for (auto& animal : animals_) {
        if (animal->isAlive()) {
            animal->incrementAge();
        }
    }
}

void World::reproducePhase() {
    std::vector<std::unique_ptr<Animal>> newborns;
    for (auto& animal : animals_) {
        if (animal->isAlive()) {
            auto child = animal->reproduce();
            if (child) {
                newborns.push_back(std::move(child));
            }
        }
    }
    for (auto& child : newborns) {
        animals_.push_back(std::move(child));
    }
}

void World::deathPhase() {
    for (size_t i = 0; i < animals_.size(); ) {
        if (!animals_[i]->isAlive()) {
            animals_.erase(animals_.begin() + i);
        } else {
            ++i;
        }
    }
}

void World::renderConsole() const {
    std::cout << cntSteps_ << "\n";
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            char symbol = '*';
            int count = 0;
            for (const auto& animal : animals_) {
                if (animal->isAlive() && animal->getX() == x && animal->getY() == y) {
                    ++count;
                    if (count == 1) {
                        symbol = animal->getSymbol();
                    } else {
                        symbol = '#';
                    }
                }
            }
            std::cout << symbol;
        }
        std::cout << "\n";
    }
}

void World::saveOutput(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out.is_open()) {
        return;
    }

    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            int count = 0;
            bool pred = false;
            for (const auto& animal : animals_) {
                if (animal->isAlive() && animal->getX() == x && animal->getY() == y) {
                    ++count;
                    pred = animal->isPredator();
                }
            }
            if (count == 0) {
                out << '*';
            } else if (pred) {
                out << '-' << count;
            } else {
                out << '+' << count;
            }
        }
        out << "\n";
    }
}
