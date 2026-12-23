#pragma once
#include <string>
#include <vector>
#include <random>
#include "game.h"

const int INPUTS = 11;
const int HIDDEN = 6;
const int WEIGHTS = HIDDEN * (INPUTS + 1) + (HIDDEN + 1);

struct Brain {
    std::vector<float> w;
    float score = 0;

    void randomize(std::mt19937 &rng);
    void mutate(std::mt19937 &rng);
    bool wantsJump(const Game &g) const;
    void save(const std::string &path) const;
    bool load(const std::string &path);
};