#include <iostream>
#include "raylib.h"

double gravity = 9.81;
double dt = 0.0;
double vy_old = 0.0;
double vx = 10.0;
double x = 0.0;
double y = 0.0;
double restitution = 0.8f;
int main(){

    InitWindow(800,400, "Physics Monorepo");
    while (!WindowShouldClose()){
        dt =  GetFrameTime();
        BeginDrawing();
        ClearBackground(RAYWHITE);
        SetTargetFPS(60);
        int radius = 5;
        double dt_fast = 2.0 * dt;
        DrawCircle(int(x), int(y), radius, RED);
        vy_old += gravity * dt_fast;
        double vy_new = -(restitution) * vy_old;
        y = y + vy_old * dt_fast;
        x = x + vx * dt_fast;
        if (y + radius >= 400){
            y = 400 - radius;
            vy_old = -(vy_old);
            vy_old = vy_new;
        }
        
        EndDrawing();
        std::cout << x << " " << y << '\n';
    }
}
