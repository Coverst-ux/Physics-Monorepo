#include "raylib.h"
#include "particles.hpp"
#include <random>
#include <algorithm>

std::vector<Particles> particles;
std::random_device rd;
std::mt19937 gen(rd());


void spawn_particles(Vector2 position, int count, float lifespan, float max_speed){
    std::uniform_real_distribution<float> particlevxdist(-max_speed,max_speed);
    std::uniform_real_distribution<float> particlevydist(-max_speed, max_speed);
    for (int i = 0; i < count; i++){
            Particles p = {particlevxdist(gen), particlevydist(gen), position, lifespan};
            particles.push_back(p);
        }
}

void update_particles(float dt){

        for (auto& p : particles){
                p.particlepos.x += p.particlevx * dt;
                p.particlepos.y += p.particlevy * dt;
                p.lifespan -= dt;
}
        std::erase_if(particles, [](const Particles& p){return p.lifespan <= 0;});
}

void draw_particles(){
    for (const auto& p : particles){
        if (p.lifespan > 0){
            DrawRectangle(p.particlepos.x,p.particlepos.y, 6, 6, ORANGE);
        }
         
    }

}