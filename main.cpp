#include <iostream>
#include <vector>
#include "raylib.h"
#include <cstddef>

double gravity = 9.81;
double dt = 0.0;
double vy_old = 0.0;
double vx = 1000.0;
Vector2 BallPos = {0.0 , 0.0};
double restitution = 0.8f;
int main(){

    InitWindow(800,400, "Physics Monorepo");
    SetTargetFPS(60);
    std::vector <std::pair<float, float>> trails;

    while (!WindowShouldClose()){
        dt =  GetFrameTime();
        BeginDrawing();
        ClearBackground(DARKGRAY);
        int radius = 5;
        double dt_fast = 2.0 * dt;
        if (trails.size() == 0){
            trails.push_back({BallPos.x,BallPos.y});
        }
        vy_old += gravity * dt_fast;
        BallPos.y += vy_old * dt_fast;
        BallPos.x += vx * dt_fast;
        if ((BallPos.x - trails.back().first) * (BallPos.x - trails.back().first)  + ( BallPos.y - trails.back().second) * ( BallPos.y - trails.back().second) > 5){
             trails.push_back({BallPos.x,BallPos.y});
        }

        


        
        if (trails.size() > 50){
            trails.erase(trails.begin());
        }
        {        for (std::size_t i = 0; i  + 1 < trails.size(); i++ ) {
            DrawLineEx({trails[i].first,trails[i].second}, {trails[i + 1].first,trails[i + 1].second}, 3.0f, BLUE);
        }}
        
        DrawCircle(int(BallPos.x), int(BallPos.y), radius, RED);
        if (BallPos.y + radius >= 400){
            double vy_new = -(restitution) * vy_old;
            BallPos.y = 400 - radius;
            vy_old = vy_new;
        }

        if (BallPos.x + radius >= 800){
            BallPos.x = 800 - radius;
            vx = -vx;

        }

        if (BallPos.x - radius <=  0){
            BallPos.x = radius;
            vx = -vx;
        }
        
        EndDrawing();
        std::cout << BallPos.x << " " << BallPos.y << '\n';
    }
}
