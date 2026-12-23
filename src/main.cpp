#include <vector>
#include "raylib.h"
#include "level.h"

using namespace std;

void updateDistance(float &distance, float &best, float dt) {
    distance += 350 * dt;
    if (distance > best) best = distance;
}

int main(){
    InitWindow(800,600,"Dash");
    SetTargetFPS(60);

    vector<obstacle> level;
    vector<star> stars;
    for (int i=0; i<100; i++){
        float size = 1;
        if (GetRandomValue(1,10) <= 2) size = 3;
        stars.push_back({ (float)GetRandomValue(0,800), (float)GetRandomValue(0,500), size*30, size });
    }

    float y = 460, velocity = 0, distance = 0, best = 0;
    bool onGround = true;
    int attempt = 1;

    while(!WindowShouldClose()){
        float dt = GetFrameTime();
        if (dt > 1.0f/30) dt = 1.0f/30;

        for (star &s : stars){
            s.star_y_coordinate += s.star_speed*dt;
            if (s.star_y_coordinate > 500){
                s.star_y_coordinate = 0;
                s.star_x_coordinate = (float)GetRandomValue(0,800);
            }
        }

        // jump
        if (IsKeyDown(KEY_SPACE) && onGround) velocity = -1000;
        float oldBottom = y + 40;
        velocity += 2500 * dt;
        y += velocity * dt;
        onGround = false;
        if (y >= 460) { y = 460; velocity = 0; onGround = true; }

        // obstacles
        fillLevel(level);
        bool dead = false;
        for (obstacle &o : level){
            o.obstacle_x_coordinate -= 350*dt;
            float ox = o.obstacle_x_coordinate, oy = o.obstacle_y_coordinate;

            if (o.IsSpike){
                if (CheckCollisionRecs({100,y,40,40}, {ox+12, oy+15, 16, 25})) dead = true;
            } else if (CheckCollisionRecs({100,y,40,40}, {ox, oy, o.obstacle_width, o.obstacle_height})){
                if (velocity >= 0 && oldBottom <= oy + 1){   // landed on top
                    y = oy - 40;
                    velocity = 0;
                    onGround = true;
                } else {
                    dead = true;                             // hit the side
                }
            }
        }

        while (!level.empty() && level.front().obstacle_x_coordinate + level.front().obstacle_width < 0)
            level.erase(level.begin());

        updateDistance(distance, best, dt);

        if (dead){
            level.clear();
            y = 460;
            velocity = 0;
            distance = 0;
            attempt++;
        }

        BeginDrawing();
        ClearBackground(DARKBLUE);
        for (const star &s : stars)
            DrawCircle((int)s.star_x_coordinate, (int)s.star_y_coordinate, s.star_size, RAYWHITE);
        DrawRectangle(0,500,800,100,BLACK);
        for (const obstacle &o : level){
            float ox = o.obstacle_x_coordinate, oy = o.obstacle_y_coordinate;
            float w = o.obstacle_width, h = o.obstacle_height;
            if (o.IsSpike) DrawTriangle({ox + w/2, oy}, {ox, oy+h}, {ox+w, oy+h}, RED);
            else DrawRectangle((int)ox, (int)oy, (int)w, (int)h, RED);
        }
        DrawRectangle(100,(int)y,40,40,YELLOW);
        DrawText(TextFormat("Attempt %d", attempt), 20, 20, 20, WHITE);
        DrawText(TextFormat("Distance %d  Best %d", (int)(distance/50), (int)(best/50)), 20, 50, 20, WHITE);
        EndDrawing();
    }
    CloseWindow();
}