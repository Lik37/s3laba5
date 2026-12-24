#include "animal.h"

Animal::Animal(int x, int y, int dir, int k)
    : x_(x), y_(y), dir_(dir % 4), k_(k > 0 ? k : 1) {
    if (dir_ < 0) {
        dir_ += 4;
    }
}

void Animal::moveSteps(int steps, int width, int height) {
    const int dx[4] = {0, 1, 0, -1};
    const int dy[4] = {-1, 0, 1, 0};

    x_ = ((x_ + dx[dir_] * steps) % width + width) % width;
    y_ = ((y_ + dy[dir_] * steps) % height + height) % height;

    ++stepsSinceTurn_;
    if (stepsSinceTurn_ >= k_) {
        dir_ = (dir_ + 1) % 4;
        stepsSinceTurn_ = 0;
    }
}
