#include "collisions.hpp"
#include <cmath>

bool check_collisions(const Body& a, const Body& b){

    double horizontal_dist = b.position.x - a.position.x;
    double vertical_dist = b.position.y - a.position.y;
    
    double dist_sq = (horizontal_dist * horizontal_dist) + (vertical_dist * vertical_dist);

    double radius_sum_sq =  (a.radius + b.radius) * (a.radius + b.radius);

    return dist_sq <= radius_sum_sq;
};

void resolve_collisions(Body& a, Body& b){

    double dx = b.position.x - a.position.x;
    double dy = b.position.y - a.position.y;

    double dist = std::sqrt(dx * dx + dy * dy);

    double normal_x = dx / dist;
    double normal_y = dy / dist;
    double relative_velocity_x = b.velocity.x - a.velocity.x;
    double relative_velocity_y = b.velocity.y - a.velocity.y;

    double velocity_along_normal = relative_velocity_x * normal_x + relative_velocity_y * normal_y;

    if (velocity_along_normal >= 0) return;

    double impulse = -2.0 * velocity_along_normal / (1.0 / a.mass + 1.0 / b.mass);

    a.velocity.x -= impulse * normal_x / a.mass;
    a.velocity.y -= impulse * normal_y / a.mass;

    b.velocity.x += impulse * normal_x / b.mass;
    b.velocity.y += impulse * normal_y / b.mass;
}
