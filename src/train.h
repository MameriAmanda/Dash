#pragma once
#include <random>
#include <vector>
#include "brain.h"

const int POPULATION = 150;
const int PARENTS = 15;
const int LEVELS = 4;
const int MAX_FRAMES = 60 * 60;   // one minute of play per level

struct Trainer {
    std::vector<Brain> population;
    std::mt19937 rng{std::random_device{}()};
    Brain best;
    int generation = 0;

    void start(const Brain &seed);
    void runGeneration();
};