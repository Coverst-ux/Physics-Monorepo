#pragma once
#include "raylib.h"

extern Vector2 BallPos;
extern double gravity;
extern double vy_old;
extern double vx;
extern double restitution;
extern bool is_grounded;
extern double air_resistance;

void update_ball(float dt);