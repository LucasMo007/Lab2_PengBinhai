#pragma once
#include "raylib.h"
#include "raymath.h"
#include <vector>

struct Trail {
    std::vector<Vector2> points;
    void Clear() { points.clear(); }
    void Add(Vector2 p) {
        if (points.empty() || Vector2Distance(points.back(), p) > 2.0f)
            points.push_back(p);
    }
    void Draw(Color c) const {
        for (size_t i = 1; i < points.size(); ++i) {
            DrawLineEx(points[i - 1], points[i], 2.0f, c);
        }
    }
};

