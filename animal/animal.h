#pragma once

#include <memory>

enum class Species {
    BUNNY,
    HUMAN,
    BEAR,
    CROCODILE
};

class Animal {
protected:
    int x_;
    int y_;
    int dir_;
    int k_;
    int stepsSinceTurn_ = 0;
    int age_ = 0;
    int satiety_ = 0;
    bool alive_ = true;

    void moveSteps(int steps, int width, int height);

public:
    Animal(int x, int y, int dir, int k);
    virtual ~Animal() = default;

    virtual void move(int width, int height) = 0;
    virtual std::unique_ptr<Animal> reproduce() = 0;
    virtual int getMaxAge() const = 0;
    virtual bool isPredator() const = 0;
    virtual Species getSpecies() const = 0;
    virtual char getSymbol() const = 0;

    void incrementAge() { ++age_; }
    void addSatiety(int amount = 1) { satiety_ += amount; }
    void kill() { alive_ = false; }

    int getX() const { return x_; }
    int getY() const { return y_; }
    int getDir() const { return dir_; }
    int getK() const { return k_; }
    int getAge() const { return age_; }
    int getSatiety() const { return satiety_; }
    bool isAlive() const { return alive_ && age_ < getMaxAge(); }
};
