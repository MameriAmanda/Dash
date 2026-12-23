#include <cmath>
#include <fstream>
#include "brain.h"

void Brain::randomize(std::mt19937 &rng){
    std::uniform_real_distribution<float> d(-2, 2);
    w.resize(WEIGHTS);
    for (float &v : w) v = d(rng);
}

void Brain::mutate(std::mt19937 &rng){
    std::uniform_real_distribution<float> chance(0, 1);
    std::normal_distribution<float> nudge(0, 0.5f);
    for (float &v : w)
        if (chance(rng) < 0.15f) v += nudge(rng);
}

static void look(const Game &g, float in[INPUTS]){
    for (int i = 0; i < INPUTS; i++) in[i] = 0;
    in[0] = (460 - g.y) / 200;
    in[1] = g.velocity / 1000;
    in[2] = g.onGround ? 1.0f : 0.0f;

    int k = 3, found = 0;
    for (const obstacle &o : g.level){
        if (o.obstacle_x_coordinate + o.obstacle_width <= 100) continue;
        in[k++] = (o.obstacle_x_coordinate - 140) / 800;
        in[k++] = (g.y + 40 - o.obstacle_y_coordinate) / 200;
        in[k++] = o.obstacle_width / 300;
        in[k++] = o.IsSpike ? 1.0f : 0.0f;
        if (++found == 2) break;
    }
}

bool Brain::wantsJump(const Game &g) const{
    float in[INPUTS];
    look(g, in);

    int n = 0;
    float hidden[HIDDEN];
    for (int h = 0; h < HIDDEN; h++){
        float sum = 0;
        for (int i = 0; i < INPUTS; i++) sum += in[i] * w[n++];
        hidden[h] = std::tanh(sum + w[n++]);
    }

    float out = 0;
    for (int h = 0; h < HIDDEN; h++) out += hidden[h] * w[n++];
    return out + w[n] > 0;
}

void Brain::save(const std::string &path) const{
    std::ofstream f(path);
    for (float v : w) f << v << "\n";
}

bool Brain::load(const std::string &path){
    std::ifstream f(path);
    w.assign(WEIGHTS, 0);
    for (float &v : w)
        if (!(f >> v)) return false;
    return true;
}