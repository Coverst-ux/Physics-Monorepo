#pragma once

struct Vector2D {
    double x = 0.0;
    double y = 0.0;
};

struct Body{
    Vector2D position;
    Vector2D velocity;
    double mass = 1.0;
    double radius = 1.0;
};

void update_body(Body& body, double dt);