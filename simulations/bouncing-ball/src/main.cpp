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
    float accumulator = 0.0f;
    const float fixed_dt = 1.0f / 60.0f;
    Vector2 PreviousBallPos = BallPos;


    std::vector<std::pair<float, float>> trails;

    InitWindow(800,400, "Physics Monorepo");
    SetTargetFPS(60);


    


    
    while (!WindowShouldClose()){
        
        // Constants/Initilization
        float dt =  GetFrameTime();
        dt = std::min(dt, 0.25f);
        accumulator += dt;
        float dt_fast = 2.0f * fixed_dt;
        
        
        while (accumulator >= fixed_dt){
            
            FlashTimer = std::max(0.0f, FlashTimer - dt_fast);
            PreviousBallPos = BallPos;
            update_ball(dt_fast);
            handle_ball_collisions(collisioncount, radius, FlashTimer);
            update_particles(dt_fast);
            
            accumulator -= fixed_dt;
        }
        
        float alpha = accumulator / fixed_dt;
        Vector2 RenderPos = {PreviousBallPos.x + (BallPos.x - PreviousBallPos.x) * alpha, 
            PreviousBallPos.y + (BallPos.y - PreviousBallPos.y) * alpha                    
        };
        
        update_trail(trails, RenderPos);

        // Rendering
        BeginDrawing();
        ClearBackground(BLACK);
        
        draw_trail(trails);
        draw_particles();
        
        // Ball
        Color BallColor = FlashTimer > 0.0f ? WHITE : RED;
        DrawCircle(int(RenderPos.x), int(RenderPos.y), radius + 6, Fade(BallColor, 0.2f));
        DrawCircle(int(RenderPos.x), int(RenderPos.y), radius, BallColor);
        
        // UI
        DrawText(TextFormat("Collisions: %i", collisioncount) , 10, 10, 20, WHITE);


        
        EndDrawing();
    }
    CloseWindow();
}
