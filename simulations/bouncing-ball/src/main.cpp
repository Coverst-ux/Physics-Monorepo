#include "raylib.h"
#include <iostream>
#include <vector>
#include <algorithm>

#include "ball/ball.hpp"
#include "physics/collisions.hpp"
#include "particles/particles.hpp"
#include "trail/trail.hpp"

int main(){

    int collisioncount = 0;
    float FlashTimer = 0.0f;
    int radius = 5;    

    std::vector<std::pair<float, float>> trails;

    InitWindow(800,400, "Physics Monorepo");
    SetTargetFPS(60);


    

    float accumulator = 0.0f;
    const float fixed_dt = 1.0f / 60.0f;
    
    while (!WindowShouldClose()){
        
        // Constants/Initilization
        float dt =  GetFrameTime();
        dt = std::min(dt, 0.25f);
        accumulator += dt;
        float dt_fast = 2.0f * fixed_dt;
        
        
        while (accumulator >= fixed_dt){
            
            FlashTimer = std::max(0.0f, FlashTimer - dt_fast);
            update_ball(dt_fast);
            handle_ball_collisions(collisioncount, radius, FlashTimer);
            update_particles(dt_fast);
            update_trail(trails);

            accumulator -= fixed_dt;
        }
        
        // Rendering
        BeginDrawing();
        ClearBackground(BLACK);
        
        draw_trail(trails);
        draw_particles();
        
        // Ball
        Color BallColor = FlashTimer > 0.0f ? WHITE : RED;
        DrawCircle(int(BallPos.x), int(BallPos.y), radius + 6, Fade(BallColor, 0.2f));
        DrawCircle(int(BallPos.x), int(BallPos.y), radius, BallColor);
        
        // UI
        DrawText(TextFormat("Collisions: %i", collisioncount) , 10, 10, 20, WHITE);


        
        EndDrawing();
    }
    CloseWindow();
}
