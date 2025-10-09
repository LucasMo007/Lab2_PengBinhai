
#include "raylib.h"
#include "raymath.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

#include "PhysicsBody.h"
#include "PhysicsSimulation.h"
#include "Trail.h"

int main() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
    InitWindow(1000, 720, "Angry Bird - Parabolic Motion (raylib, modular)");
    SetTargetFPS(60);

    Rectangle platform{ 60, 520, 120, 24 };
    Rectangle ground{ 0,  700, 2000, 40 };

    // float radius = 10.0f;   // REMOVE: now per-body

    Vector2 launchPosition{
        platform.x + platform.width - 10.0f, // 10.0f was radius; keep aim point similar
        platform.y - 10.0f
    };

    float launchAngleDeg = 45.0f;
    float launchSpeed = 500.0f;

    float gravityAngleDeg = 90.0f;
    float gravityMag = 600.0f;

    PhysicsSimulation sim;

    // --- Moving sphere (the "bird") ---
    PhysicsBody bird;
    bird.position = launchPosition;
    bird.velocity = { 0,0 };
    bird.active = false;
    bird.shape = ShapeType::Sphere;
    bird.radius = 10.0f;
    bird.baseColor = ORANGE;         // will turn RED on overlap
    sim.Add(&bird);

    // --- Static target sphere to test collisions ---
    PhysicsBody target;
    target.position = { 700.0f, 520.0f }; // adjust as you like
    target.velocity = { 0,0 };
    target.active = false;              // static (not integrated)
    target.shape = ShapeType::Sphere;
    target.radius = 24.0f;
    target.baseColor = DARKBLUE;           // will turn RED on overlap
    sim.Add(&target);

    Trail trail;

    auto Launch = [&]() {
        bird.active = true;
        bird.position = launchPosition;

        float rad = launchAngleDeg * DEG2RAD;
        bird.velocity.x = launchSpeed * cosf(rad);
        bird.velocity.y = -launchSpeed * sinf(rad);
        trail.Clear();
        trail.Add(bird.position);
        };

    auto SetAnglePreset = [&](int key) {
        if (key == KEY_ONE)   launchAngleDeg = 0.0f;
        if (key == KEY_TWO)   launchAngleDeg = 45.0f;
        if (key == KEY_THREE) launchAngleDeg = 60.0f;
        if (key == KEY_FOUR)  launchAngleDeg = 90.0f;
        };

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        if (IsKeyPressed(KEY_SPACE)) Launch();

        if (IsKeyPressed(KEY_ONE) || IsKeyPressed(KEY_TWO) ||
            IsKeyPressed(KEY_THREE) || IsKeyPressed(KEY_FOUR)) {
            SetAnglePreset(GetKeyPressed());
        }

        float stepAngle = (IsKeyDown(KEY_LEFT_SHIFT) ? 120.0f : 60.0f) * dt;
        float stepSpeed = (IsKeyDown(KEY_LEFT_SHIFT) ? 600.0f : 300.0f) * dt;
        if (IsKeyDown(KEY_LEFT))  launchAngleDeg -= stepAngle;
        if (IsKeyDown(KEY_RIGHT)) launchAngleDeg += stepAngle;
        if (IsKeyDown(KEY_UP))    launchSpeed += stepSpeed;
        if (IsKeyDown(KEY_DOWN))  launchSpeed = std::max(0.0f, launchSpeed - stepSpeed);
        launchAngleDeg = Clamp(launchAngleDeg, -89.0f, 90.0f);

        float gAngStep = 120.0f * dt;
        float gMagStep = 600.0f * dt;
        if (IsKeyDown(KEY_J)) gravityAngleDeg -= gAngStep;
        if (IsKeyDown(KEY_L)) gravityAngleDeg += gAngStep;
        if (IsKeyDown(KEY_I)) gravityMag += gMagStep;
        if (IsKeyDown(KEY_K)) gravityMag = std::max(0.0f, gravityMag - gMagStep);

        float gRad = gravityAngleDeg * DEG2RAD;
        sim.gravity.x = gravityMag * cosf(gRad);
        sim.gravity.y = gravityMag * sinf(gRad);

        float posStep = (IsKeyDown(KEY_LEFT_SHIFT) ? 360.0f : 180.0f) * dt;
        if (IsKeyDown(KEY_A)) launchPosition.x -= posStep;
        if (IsKeyDown(KEY_D)) launchPosition.x += posStep;
        if (IsKeyDown(KEY_W)) launchPosition.y -= posStep;
        if (IsKeyDown(KEY_S)) launchPosition.y += posStep;
        if (!bird.active) bird.position = launchPosition;

        if (bird.active) {
            sim.Step(dt);
            trail.Add(bird.position);

            // deactivate bird when off-screen or "ground hit"
            if (bird.position.y > ground.y - bird.radius ||
                bird.position.x > GetScreenWidth() + 50 ||
                bird.position.x < -50) {
                bird.active = false;
            }
        }
        else {
            // still run collision checks so target can be red if touching idle bird
            sim.Step(0.0f);
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawRectangleRec(platform, ColorAlpha(GRAY, 0.9f));
        DrawRectangleRec(ground, ColorAlpha(DARKGRAY, 0.9f));

        // Launch direction gizmo
        {
            float rad = launchAngleDeg * DEG2RAD;
            Vector2 dir{ cosf(rad), -sinf(rad) };
            Vector2 start = launchPosition;
            Vector2 end = Vector2Add(start, Vector2Scale(dir, launchSpeed * 0.35f));
            DrawLineEx(start, end, 4.0f, RED);
            DrawCircleV(start, 6.0f, MAROON);
        }

        // Gravity gizmo
        {
            Vector2 gStart{ 100, 120 };
            Vector2 gEnd = Vector2Add(gStart, Vector2Scale(sim.gravity, 0.08f));
            DrawLineEx(gStart, gEnd, 4.0f, BLUE);
            DrawCircleV(gStart, 5.0f, DARKBLUE);
            DrawText("Gravity", (int)gStart.x - 50, (int)gStart.y - 18, 16, DARKBLUE);
        }

        // Trail
        trail.Draw(ORANGE);

        // --- Draw spheres: RED if overlapping, else baseColor ---
        DrawCircleV(bird.position, bird.radius, bird.isOverlapping ? RED : bird.baseColor);
        DrawCircleV(target.position, target.radius, target.isOverlapping ? RED : target.baseColor);

        // HUD
        DrawRectangle(10, 10, 560, 190, Fade(BLACK, 0.06f));
        DrawRectangleLines(10, 10, 560, 190, Fade(BLACK, 0.2f));
        char buf[600];
        std::snprintf(buf, sizeof(buf),
            "Launch pos: (%.1f, %.1f)\n"
            "Angle: %.1f deg   Speed: %.1f px/s\n"
            "Gravity: mag=%.1f  ang=%.1f deg (0=right, 90=down)\n"
            "Time: %.2f s   Active: %s\n"
            "Overlap: bird=%s  target=%s",
            launchPosition.x, launchPosition.y,
            launchAngleDeg, launchSpeed,
            gravityMag, gravityAngleDeg,
            sim.time, bird.active ? "yes" : "no",
            bird.isOverlapping ? "YES" : "no",
            target.isOverlapping ? "YES" : "no");
        DrawText(buf, 22, 18, 18, BLACK);

        DrawText("SPACE=Launch | 1/2/3/4 => 0/45/60/90 deg", 16, 210, 18, DARKGRAY);
        DrawText("Arrow L/R=angle  Arrow U/D=speed | J/L=gravity dir  I/K=gravity mag", 16, 232, 18, DARKGRAY);
        DrawText("W/A/S/D=move launch pos    | Shift=fast adjust", 16, 254, 18, DARKGRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
