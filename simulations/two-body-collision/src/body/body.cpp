#include "body.hpp"

void update_body(Body& body, double dt){

    double x_new = body.position.x + body.velocity.x * dt;
    double y_new = body.position.y + body.velocity.y * dt;

    body.position.x = x_new;
    body.position.y = y_new;
};