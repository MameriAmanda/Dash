#include <algorithm>
#include "train.h"

// average distance over several levels, in the same units as the screen counter
static float evaluate(const Brain &b, const std::vector<unsigned> &seeds){
    float total = 0;
    Game g;
    for (unsigned seed : seeds){
        g.reset(seed);
        for (int f = 0; f < MAX_FRAMES && !g.dead; f++)
            g.step(b.wantsJump(g));
        total += g.distance / 50;
    }
    return total / seeds.size();
}

void Trainer::start(const Brain &seed){
    population.assign(POPULATION, seed);
    for (int i = 1; i < POPULATION; i++) population[i].randomize(rng);
    best = seed;
    generation = 0;
}

void Trainer::runGeneration(){
    // new levels every generation, so it can't just memorise one
    std::vector<unsigned> seeds(LEVELS);
    for (unsigned &s : seeds) s = rng();

    for (Brain &b : population) b.score = evaluate(b, seeds);
    std::sort(population.begin(), population.end(),
              [](const Brain &a, const Brain &b){ return a.score > b.score; });
    best = population[0];
    generation++;

    // keep the best ones, replace the rest with mutated copies of them
    std::uniform_int_distribution<int> pick(0, PARENTS - 1);
    for (int i = PARENTS; i < POPULATION; i++){
        population[i] = population[pick(rng)];
        population[i].mutate(rng);
    }
}