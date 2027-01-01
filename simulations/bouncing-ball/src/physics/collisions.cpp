#include "collisions.hpp"
#include <cmath>
#include "ball/ball.hpp"
#include "particles/particles.hpp"

void handle_ball_collisions(int& collisioncount, int radius, float& FlashTimer){

    if (BallPos.y + radius >= 400 && vy_old > 0){
            double vy_new = -(restitution) * vy_old;

            if (std::abs(vy_new) < 5.0){
                vy_new = 0;
                is_grounded = true;
            }
            else {
                is_grounded = false;
            }

            BallPos.y = 400 - radius;
            vy_old = vy_new;
            collisioncount++;
            FlashTimer = 0.15f;
            spawn_particles(BallPos, 8, 0.3f, 150);
            
        }
        
        if (BallPos.y - radius <= 0 && vy_old < 0){
            is_grounded = false;
            double vy_new = -(restitution) * vy_old;
            BallPos.y = radius;
            vy_old = vy_new;
            collisioncount++;
            FlashTimer = 0.15f; 
            spawn_particles(BallPos, 8, 0.3f, 150);
        }

        if (BallPos.x + radius >= 800 && vx > 0){
            vx = -(restitution) * vx;
            BallPos.x = 800 - radius;
            collisioncount++;
            FlashTimer = 0.15f;
            spawn_particles(BallPos, 8, 0.3f, 150);
        }

        if (BallPos.x - radius <=  0 && vx < 0){
            vx = -(restitution) * vx;
            BallPos.x = radius;
            collisioncount++;
            FlashTimer = 0.15f;
            spawn_particles(BallPos, 8, 0.3f, 150);
}
}
