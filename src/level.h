#pragma once
#include <random>
#include <vector>

struct star{
    float star_x_coordinate , star_y_coordinate, star_speed,star_size;
};


struct obstacle{
    float obstacle_x_coordinate , obstacle_y_coordinate , obstacle_width , obstacle_height;
    bool IsSpike;

};

void fillLevel(std::vector<obstacle> &level,std::mt19937 &rng);