#include <iostream>
#include <vector>
#include "raylib.h"
#include <cstddef>
#include <string>
#include <algorithm>

double gravity = 9.81;
float dt = 0.0;
double vy_old = 100.0;
double vx = 100.0;
Vector2 BallPos = {0.0 , 0.0};
double restitution = 0.8f;

int main(){

    InitWindow(800,400, "Physics Monorepo");
    SetTargetFPS(60);
    std::vector <std::pair<float, float>> trails;
    int collisioncount = 0;
    float FlashTimer = 0.0f;

    while (!WindowShouldClose()){
        
        // Constants/Initilization
        dt =  GetFrameTime();
        FlashTimer = std::max(0.0f, FlashTimer - dt);
        BeginDrawing();
        ClearBackground(BLACK);
        int radius = 5;
        double dt_fast = 2.0 * dt;

        // guard: trail cant be empty
        if (trails.size() == 0){
            trails.push_back({BallPos.x,BallPos.y});
        }


        // Physics loop
        vy_old += gravity * dt_fast;
        BallPos.y += vy_old * dt_fast;
        BallPos.x += vx * dt_fast;
        if ((BallPos.x - trails.back().first) * (BallPos.x - trails.back().first)  + ( BallPos.y - trails.back().second) * ( BallPos.y - trails.back().second) > 5){
             trails.push_back({BallPos.x,BallPos.y});
        }

        if (trails.size() > 50){
            trails.erase(trails.begin());
        }

        // trail rendering loop
        for (std::size_t i = 0; i + 1 < trails.size(); i++) {
            DrawLineEx(
                {trails[i].first, trails[i].second},
                {trails[i + 1].first, trails[i + 1].second},
                3.0f, BLUE
            );
        }
        
        // Collision physics
        if (BallPos.y + radius >= 400){
            double vy_new = -(restitution) * vy_old;
            BallPos.y = 400 - radius;
            vy_old = vy_new;
            collisioncount++;
            FlashTimer = 0.15f;
        }
        if (BallPos.y - radius <= 0){
            double vy_new = -(restitution) * vy_old;
            BallPos.y = radius;
            vy_old = vy_new;
            collisioncount++;
            FlashTimer = 0.15f;
        }

        if (BallPos.x + radius >= 800){
            vx = -(restitution) * vx;
            BallPos.x = 800 - radius;
            collisioncount++;
            FlashTimer = 0.15f;
        }

        if (BallPos.x - radius <=  0){
            vx = -(restitution) * vx;
            BallPos.x = radius;
            collisioncount++;
            FlashTimer = 0.15f;
        }

        // UI
        DrawText(TextFormat("Collisions: %i", collisioncount) , 10, 10, 20, WHITE);

        // Ball 
        Color BallColor = FlashTimer > 0.0f ? WHITE : RED;
        DrawCircle(int(BallPos.x), int(BallPos.y), radius, BallColor);

        
        EndDrawing();
        std::cout << BallPos.x << " " << BallPos.y << '\n';
    }
}
