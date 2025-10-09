
#pragma once
#include "raylib.h"

enum class ShapeType { None, Sphere };

struct PhysicsBody
{
    Vector2 position{ 0,0 };
    Vector2 velocity{ 0,0 };
    float   drag = 0.0f;
    float   mass = 1.0f;
    bool    active = true;

    // --- Collision shape ---
    ShapeType shape = ShapeType::None;
    float radius = 0.0f;     // used when shape == Sphere

    // --- Debug/visual ---
    bool  isOverlapping = false;   // set by collision system
    Color baseColor = DARKGRAY;    // draw base; turn RED if overlapping
};
