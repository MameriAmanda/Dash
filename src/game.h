#pragma once
#include <vector>
#include <random>
#include "level.h"

struct Game {
    std::vector<obstacle> level;
    std::mt19937 rng;
    float y, velocity, distance;
    bool onGround, dead;

    void reset(unsigned seed);
    void step(bool jump);
};