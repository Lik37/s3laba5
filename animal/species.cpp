#include "species.h"

Bunny::Bunny(int x, int y, int dir, int k)
    : Animal(x, y, dir, k) {}

void Bunny::move(int width, int height) {
    moveSteps(1, width, height);
}

std::unique_ptr<Animal> Bunny::reproduce() {
    if (age_ == 5 || age_ == 10) {
        return std::make_unique<Bunny>(x_, y_, dir_, k_);
    }
    return nullptr;
}

Predator::Predator(int x, int y, int dir, int k)
    : Animal(x, y, dir, k) {}

void Predator::move(int width, int height) {
    moveSteps(2, width, height);
}

Human::Human(int x, int y, int dir, int k)
    : Predator(x, y, dir, k) {}

std::unique_ptr<Animal> Human::reproduce() {
    if (satiety_ >= 2) {
        satiety_ -= 2;
        return std::make_unique<Human>(x_, y_, dir_, k_);
    }
    return nullptr;
}

Bear::Bear(int x, int y, int dir, int k)
    : Predator(x, y, dir, k) {}

std::unique_ptr<Animal> Bear::reproduce() {
    if (satiety_ >= 2) {
        satiety_ -= 2;
        return std::make_unique<Bear>(x_, y_, dir_, k_);
    }
    return nullptr;
}

Crocodile::Crocodile(int x, int y, int dir, int k)
    : Predator(x, y, dir, k) {}

std::unique_ptr<Animal> Crocodile::reproduce() {
    if (satiety_ >= 2) {
        satiety_ -= 2;
        return std::make_unique<Crocodile>(x_, y_, dir_, k_);
    }
    return nullptr;
}
