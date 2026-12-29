#include <iostream>
#include <vector>
#include "raylib.h"
#include <cstddef>
#include <string>
#include <algorithm>
#include <random>
double gravity = 9.81;
float dt = 0.0;
double vy_old = 100.0;
double vx = 100.0;
Vector2 BallPos = {0.0 , 0.0};
double restitution = 0.8f;

struct Particles {
    float particlevx;
    float particlevy;
    Vector2 particlepos;
    float lifespan;
};

std::vector<Particles> particles;
std::random_device rd;
std::mt19937 gen(rd());

int main(){

    InitWindow(800,400, "Physics Monorepo");
    SetTargetFPS(60);
    std::vector <std::pair<float, float>> trails;
    int collisioncount = 0;
    float FlashTimer = 0.0f;

    std::uniform_real_distribution<float> particlevxdist(-150.0f, 150.0f);
    std::uniform_real_distribution<float> particlevydist(-150.0f, 150.0f);
    

    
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

        // particle updating
        for (auto& p : particles){
                p.particlepos.x += p.particlevx * dt;
                p.particlepos.y += p.particlevy * dt;
                p.lifespan -= dt;

                if (p.lifespan > 0){
                    DrawRectangle(int(p.particlepos.x), int(p.particlepos.y), 6, 6, ORANGE);
                }
            }

        std::erase_if(particles, [](const Particles& p){return p.lifespan <= 0;});

        // Collision physics
        if (BallPos.y + radius >= 400){
            double vy_new = -(restitution) * vy_old;
            BallPos.y = 400 - radius;
            vy_old = vy_new;
            collisioncount++;
            FlashTimer = 0.15f;

            for (int i = 0; i < 8; i++){
                Particles p1 = {particlevxdist(gen), particlevydist(gen), {BallPos.x, BallPos.y}, 0.3f};
                particles.push_back(p1);
            }
        }
        
        if (BallPos.y - radius <= 0){
            double vy_new = -(restitution) * vy_old;
            BallPos.y = radius;
            vy_old = vy_new;
            collisioncount++;
            FlashTimer = 0.15f; 

            for (int i = 0; i < 8; i++){
                Particles p2 = {particlevxdist(gen), particlevydist(gen), {BallPos.x, BallPos.y}, 0.3f};
                particles.push_back(p2);
            }
        }

        if (BallPos.x + radius >= 800){
            vx = -(restitution) * vx;
            BallPos.x = 800 - radius;
            collisioncount++;
            FlashTimer = 0.15f;
            for (int i = 0; i < 8; i++){
                Particles p3 = {particlevxdist(gen), particlevydist(gen), {BallPos.x, BallPos.y}, 0.3f};
                particles.push_back(p3);
            }
        }

        if (BallPos.x - radius <=  0){
            vx = -(restitution) * vx;
            BallPos.x = radius;
            collisioncount++;
            FlashTimer = 0.15f;
            
            for (int i = 0; i < 8; i++){
                Particles p4 = {particlevxdist(gen), particlevydist(gen), {BallPos.x, BallPos.y}, 0.3f};
                particles.push_back(p4);
            }
        }

        // UI
        DrawText(TextFormat("Collisions: %i", collisioncount) , 10, 10, 20, WHITE);

        // Ball
        Color BallColor = FlashTimer > 0.0f ? WHITE : RED;
        DrawCircle(int(BallPos.x), int(BallPos.y), radius + 6, Fade(BallColor, 0.2f));
        DrawCircle(int(BallPos.x), int(BallPos.y), radius, BallColor);

        
        EndDrawing();
        std::cout << BallPos.x << " " << BallPos.y << '\n';
    }
}
