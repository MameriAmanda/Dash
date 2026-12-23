#include <vector>
#include "raylib.h"
#include "game.h"
#include "brain.h"
#include "train.h"

using namespace std;

struct star{
    float x, y, speed, size;
};

int main(){
    InitWindow(800,600,"Dash");
    SetTargetFPS(60);

    vector<star> stars;
    for (int i=0; i<100; i++){
        float size = 1;
        if (GetRandomValue(1,10) <= 2) size = 3;
        stars.push_back({ (float)GetRandomValue(0,800), (float)GetRandomValue(0,500), size*30, size });
    }

    Game game;
    game.reset(GetRandomValue(1,1000000));
    float best = 0;
    int attempt = 1;
    std::mt19937 r(std::random_device{}());
    Brain brain;
    if (!brain.load("brain.txt")) brain.randomize(r);
    Trainer trainer;
    trainer.start(brain);
    bool training = false;

    while(!WindowShouldClose()){
        for (star &s : stars){
            s.y += s.speed/60;
            if (s.y > 500){
                s.y = 0;
                s.x = (float)GetRandomValue(0,800);
            }
        } 

        if (IsKeyPressed(KEY_T)) training = !training;
        if (training){
            trainer.runGeneration();
            brain = trainer.best;
            brain.save("brain.txt");
        }

        game.step(brain.wantsJump(game));
        if (game.distance > best) best = game.distance;
        if (game.dead){
            game.reset(GetRandomValue(1,1000000));
            attempt++;
        }

        BeginDrawing();
        ClearBackground(DARKBLUE);
        for (const star &s : stars)
            DrawCircle((int)s.x, (int)s.y, s.size, RAYWHITE);
        DrawRectangle(0,500,800,100,BLACK);
        for (const obstacle &o : game.level){
            float ox = o.obstacle_x_coordinate, oy = o.obstacle_y_coordinate;
            float w = o.obstacle_width, h = o.obstacle_height;
            if (o.IsSpike) DrawTriangle({ox + w/2, oy}, {ox, oy+h}, {ox+w, oy+h}, RED);
            else DrawRectangle((int)ox, (int)oy, (int)w, (int)h, RED);
        }
        DrawRectangle(100,(int)game.y,40,40,YELLOW);
        DrawText(TextFormat("Attempt %d", attempt), 20, 20, 20, WHITE);
        DrawText(TextFormat("Distance %d  Best %d", (int)(game.distance/50), (int)(best/50)), 20, 50, 20, WHITE);
        
        DrawText(TextFormat("Generation %d  Score %d  [T] %s", trainer.generation, (int)trainer.best.score,
         training ? "stop training" : "train"), 20, 80, 20, WHITE);

         EndDrawing();
    }
    CloseWindow();
}