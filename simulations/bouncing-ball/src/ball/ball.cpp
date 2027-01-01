#include "ball.hpp"

Vector2 BallPos = {0.0f, 0.0f};
double gravity = 9.81;
double vy_old = 100.0;
double vx = 100.0;
double restitution = 0.8;
bool is_grounded = false;

void update_ball(float dt_fast){
    if (!is_grounded){   
        vy_old += gravity * dt_fast;
        BallPos.y += vy_old * dt_fast;
    }
    BallPos.x += vx * dt_fast;
}
