#include <stdio.h>
#include "raylib.h"

#define WIDTH 1600.0
#define HEIGHT 900.0
#define FPS 60

#define NUM_PARTICLES 50

typedef struct {
    float x, y;
    float vx, vy;
    float radius;
    float mass;  
} Particle;

void DrawParticle(Particle* particle, Color color);

int main() {
    printf("Hello!\n");
    InitWindow(WIDTH, HEIGHT, "Particle Simulation >w<");
    SetTargetFPS(FPS);

    Particle p1 = (Particle) {
        WIDTH / 2,
        HEIGHT / 2,
        0,
        0,
        100,
        5
    };

    while (!WindowShouldClose()) {
        BeginDrawing();
            DrawParticle(&p1, YELLOW);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}

void DrawParticle(Particle* particle, Color color) {
    DrawCircle(particle->x, particle->y, particle->radius, color);
}