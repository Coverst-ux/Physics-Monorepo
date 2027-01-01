#include "ball.hpp"
#include <algorithm>

Vector2 BallPos = {0.0f, 0.0f};
double gravity = 9.81;
double vy_old = 100.0;
double vx = 100.0;
double restitution = 0.8;
double Coefficient_of_Friction  = 0.3;
bool is_grounded = false;

void update_ball(float dt_fast){

    if (!is_grounded){   
        vy_old += gravity * dt_fast;
        BallPos.y += vy_old * dt_fast;
    }

    else{
    if (vx > 0){
        vx = std::max(0.0, vx - Coefficient_of_Friction * gravity * dt_fast);
    }

    if (vx < 0){
        vx = std::min(0.0, vx + Coefficient_of_Friction * gravity * dt_fast);
    }
}   
    BallPos.x += vx * dt_fast;

}
