#include <iostream>
#include <vector>
#include "raylib.h"

using namespace std;
struct star{
    float star_x_coordinate , star_y_coordinate, star_speed,star_size;
};
struct obstacle{
    float obstacle_x_coordinate , obstacle_y_coordinate , obstacle_width , obstacle_height;
    bool IsSpike;

};

void RestartLevel(vector<obstacle>& level, const vector<obstacle>& originalLevel,
                  float& y, float& velocity) {
    level = originalLevel;
    y = 460;
    velocity = 0;
}

int main(){
    InitWindow(800,600,"Dash");
    SetTargetFPS(60);
    vector<obstacle> level = { 
        {  700, 460,  40, 40, true  }, 
        { 1100, 460,  40, 40, true  }, 
        { 1500, 460,  40, 40, true  }, 
        { 1540, 460,  40, 40, true  }, 
        { 1950, 460, 200, 40, false }, 
        { 2500, 460, 120, 40, false }, 
        { 2750, 420, 120, 80, false }, 
        { 3300, 460,  40, 40, true  }, 
        { 3700, 460,  40, 40, true  }, 
    };

    vector<obstacle> originalLevel = level;
    const float Length = 4200;


    vector<star> stars;
    for (int i=0; i<100;i++){
        float size = 1;
        if ( GetRandomValue(1,10)<=2 ) size = 3;

        stars.push_back({
            (float)GetRandomValue(0,800),
            (float)GetRandomValue(0,500),
            size*30,
            size
        });
    }

    float y=460 , velocity = 0;
    int attempt = 1;
    while(!WindowShouldClose()){
        float dt = GetFrameTime();
        for (star &s : stars){
            s.star_y_coordinate += s.star_speed*dt;
            if(s.star_y_coordinate>500){
                s.star_y_coordinate=0;
                s.star_x_coordinate= (float)GetRandomValue(0,800);
            }
        }

        if(IsKeyDown(KEY_SPACE)&& y>= 460) velocity = -1000;
        velocity += 2000 * dt; 
        y += velocity * dt;
        if(y>=460){y=460 ; velocity=0;}

        for(obstacle &o : level){
        o.obstacle_x_coordinate-= 350*dt;
        }

        Rectangle player = {100, y, 40, 40};

        bool collision = false;

        for (const obstacle &o : level) {
            Rectangle obs = {
                o.obstacle_x_coordinate,
                o.obstacle_y_coordinate,
                o.obstacle_width,
                o.obstacle_height
            };

            if (CheckCollisionRecs(player, obs)) {
                collision = true;
                break;
            }
        }

        if (collision) {
            RestartLevel(level, originalLevel, y, velocity);
            attempt++;
        }

        


        BeginDrawing();
        ClearBackground(DARKBLUE);
        DrawText(TextFormat("Attempt %d", attempt), 20, 20, 20, WHITE);
        for (const star &s : stars){
            DrawCircle((int)s.star_x_coordinate,(int)s.star_y_coordinate,s.star_size, RAYWHITE);
        }
        
        DrawRectangle(0,500,800,100,BLACK);
        for (const obstacle &o : level) {
            if(!o.IsSpike){
                DrawRectangle(
                    (int)o.obstacle_x_coordinate,
                    (int)o.obstacle_y_coordinate,
                    (int)o.obstacle_width,
                    (int)o.obstacle_height,
                    RED
                ); 
            }
            else{
                DrawTriangle(
                    {o.obstacle_x_coordinate + o.obstacle_width / 2, o.obstacle_y_coordinate},        // top
                    {o.obstacle_x_coordinate, o.obstacle_y_coordinate + o.obstacle_height},           // bottom left
                    {o.obstacle_x_coordinate + o.obstacle_width, o.obstacle_y_coordinate + o.obstacle_height},  // bottom right
                    RED
                );
            }
        }
        DrawRectangle(100,(int)y,40,40,YELLOW);
        EndDrawing();
    }
    CloseWindow();
}
