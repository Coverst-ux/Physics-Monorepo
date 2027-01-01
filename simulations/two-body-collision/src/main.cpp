#include "raylib.h"
#include "body/body.hpp"
#include "physics/collisions.hpp"

Body bodyA{
    {200.0, 300.0}, // position
    {80.0, 0.0}, // velocity
    2.0, // mass
    25.0 // radius
};

Body bodyB{
    {600.0, 300.0}, // position
    {-40.0, 0.0}, // velocity
    4.0, // mass
    35.0 // radus
};

int main(){

    InitWindow(800, 600, "Two-Body Collision");
    SetTargetFPS(60);

    while (!WindowShouldClose()){
        double dt = GetFrameTime();

        update_body(bodyA, dt);
        update_body(bodyB, dt);

        if (check_collisions(bodyA, bodyB)){
            // collision detected
            resolve_collisions(bodyA, bodyB);
        };
        BeginDrawing();
        ClearBackground(BLACK);

        DrawCircle(static_cast<int>(bodyA.position.x), static_cast<int>(bodyA.position.y), static_cast<float>(bodyA.radius), RED);
        DrawCircle(static_cast<int>(bodyB.position.x), static_cast<int>(bodyB.position.y), static_cast<float>(bodyB.radius), BLUE);
        EndDrawing();
    }
    CloseWindow();
}