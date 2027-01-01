#pragma once
#include "body.hpp"

bool check_collisions(const Body& a, const Body& b);
void resolve_collisions(Body& a, Body& b);