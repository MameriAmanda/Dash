#include "level.h"
#include "raylib.h"

static void AddPattern(std::vector<obstacle> &level , float x ){
    int type = GetRandomValue(0,4);
    if (type == 0) {                       
        level.push_back({ x, 460, 40, 40, true });
    } else if (type == 1) {                
        level.push_back({ x, 460, 40, 40, true });
        level.push_back({ x + 40, 460, 40, 40, true });
    } else if (type == 2) {                
        level.push_back({ x, 460, 160, 40, false });
        if(GetRandomValue(1,10)<=2){level.push_back({ x, 460, 160, 40, false });}
    } else if (type == 3) {                               
        for (int i = 0; i < 3; i++) {
            float height = 40.0f * (i + 1);
            level.push_back({ x + i * 300, 500 - height, 300, height, false });
        }
    }
    else{
        level.push_back({ x, 460, 40, 40, false });
    }
}

void fillLevel(std::vector<obstacle> &level) {
    float end = 800;
    if (!level.empty()) end = level.back().obstacle_x_coordinate+ level.back().obstacle_width;

    while (end < 1600) {                   
        AddPattern(level, end + GetRandomValue(400, 550));   
        end = level.back().obstacle_x_coordinate + level.back().obstacle_width;
    }
}