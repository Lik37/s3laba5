#pragma once

#include "animal.h"

class Bunny : public Animal {
public:
    Bunny(int x, int y, int dir, int k);

    void move(int width, int height) override;
    std::unique_ptr<Animal> reproduce() override;
    int getMaxAge() const override { return 25; }
    bool isPredator() const override { return false; }
    Species getSpecies() const override { return Species::BUNNY; }
    char getSymbol() const override { return 'Y'; }
};

class Predator : public Animal {
public:
    Predator(int x, int y, int dir, int k);

    void move(int width, int height) override;
    int getMaxAge() const override { return 35; }
    bool isPredator() const override { return true; }
};

class Human : public Predator {
public:
    Human(int x, int y, int dir, int k);

    std::unique_ptr<Animal> reproduce() override;
    Species getSpecies() const override { return Species::HUMAN; }
    char getSymbol() const override { return 'H'; }
};

class Bear : public Predator {
public:
    Bear(int x, int y, int dir, int k);

    std::unique_ptr<Animal> reproduce() override;
    Species getSpecies() const override { return Species::BEAR; }
    char getSymbol() const override { return 'B'; }
};

class Crocodile : public Predator {
public:
    Crocodile(int x, int y, int dir, int k);

    std::unique_ptr<Animal> reproduce() override;
    Species getSpecies() const override { return Species::CROCODILE; }
    char getSymbol() const override { return 'C'; }
};
