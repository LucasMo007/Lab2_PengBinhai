
#include "PhysicsSimulation.h"
#include "PhysicsBody.h"
#include "raymath.h"

void PhysicsSimulation::Add(PhysicsBody* b) {
    bodies.push_back(b);
}

void PhysicsSimulation::Step(float dt) {
    time += dt;

    // Integrate
    for (auto* b : bodies) {
        if (!b || !b->active) continue;
        b->velocity.x += gravity.x * dt;
        b->velocity.y += gravity.y * dt;
        b->position.x += b->velocity.x * dt;
        b->position.y += b->velocity.y * dt;
    }

    // Collisions (sets isOverlapping flags)
    CollideAll();
}

void PhysicsSimulation::CollideAll() {
    // reset flags
    for (auto* b : bodies) if (b) b->isOverlapping = false;

    // pairwise checks
    const int n = (int)bodies.size();
    for (int i = 0; i < n; ++i) {
        PhysicsBody* a = bodies[i];
        if (!a) continue;

        for (int j = i + 1; j < n; ++j) {
            PhysicsBody* c = bodies[j];
            if (!c) continue;

            // Sphere-Sphere only
            if (a->shape == ShapeType::Sphere && c->shape == ShapeType::Sphere) {
                float sumR = a->radius + c->radius;
                float dist = Vector2Distance(a->position, c->position);
                if (dist < sumR) {
                    a->isOverlapping = true;
                    c->isOverlapping = true;
                }
            }
        }
    }
}
