#pragma once
#include "raylib.h"

struct Particles {
    float particlevx;
    float particlevy;
    Vector2 particlepos;
    float lifespan;
};

void spawn_particles(Vector2 position, int count, float lifespan, float max_speed);
void update_particles(float dt);
void draw_particles();