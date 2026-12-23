#include "game.h"
#include "raylib.h"

void Game::reset(unsigned seed){
    rng.seed(seed);
    level.clear();
    y = 460; velocity = 0; distance = 0;
    onGround = true; dead = false;
    fillLevel(level, rng);
}

void Game::step(bool jump){
    const float dt = 1.0f/60;

    if (jump && onGround) velocity = -1000;
    float oldBottom = y + 40;
    velocity += 2500 * dt;
    y += velocity * dt;
    onGround = false;
    if (y >= 460) { y = 460; velocity = 0; onGround = true; }

    fillLevel(level, rng);
    for (obstacle &o : level){
        o.obstacle_x_coordinate -= 350*dt;
        float ox = o.obstacle_x_coordinate, oy = o.obstacle_y_coordinate;

        if (o.IsSpike){
            if (CheckCollisionRecs({100,y,40,40}, {ox+12, oy+15, 16, 25})) dead = true;
        } else if (CheckCollisionRecs({100,y,40,40}, {ox, oy, o.obstacle_width, o.obstacle_height})){
            if (velocity >= 0 && oldBottom <= oy + 1){
                y = oy - 40;
                velocity = 0;
                onGround = true;
            } else {
                dead = true;
            }
        }
    }

    while (!level.empty() && level.front().obstacle_x_coordinate + level.front().obstacle_width < 0)
        level.erase(level.begin());

    distance += 350 * dt;
}