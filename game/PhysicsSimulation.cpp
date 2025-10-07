#include "PhysicsSimulation.h"
#include "PhysicsBody.h"

void PhysicsSimulation::Add(PhysicsBody* b) {
    bodies.push_back(b);
}

void PhysicsSimulation::Step(float dt) {
    time += dt;
    for (auto* b : bodies) {
        if (!b || !b->active) continue;
        
        b->velocity.x += gravity.x * dt;
        b->velocity.y += gravity.y * dt;
        b->position.x += b->velocity.x * dt;
        b->position.y += b->velocity.y * dt;
    }
}
