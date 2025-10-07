#pragma once
#include "raylib.h"

struct PhysicsBody {
    Vector2 position{ 0,0 };
    Vector2 velocity{ 0,0 };
    float   drag = 0.0f;   
    float   mass = 1.0f;   
    bool    active = true;
};
