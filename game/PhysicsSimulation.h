//#pragma once
//#include "raylib.h"
//#include <vector>
//
//struct PhysicsBody;
//

#pragma once
#include "raylib.h"
#include <vector>

struct PhysicsBody;

class PhysicsSimulation {
public:
    float   time = 0.0f;
    Vector2 gravity{ 0.0f, 600.0f };
    void Add(PhysicsBody* b);
    void Step(float dt);

private:
    std::vector<PhysicsBody*> bodies;

    void CollideAll();  // NEW: pairwise collision checks (sphere-sphere)
};

