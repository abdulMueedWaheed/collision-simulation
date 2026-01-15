#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "raylib.h"

#define WIDTH 1600
#define HEIGHT 900
#define FPS 60

#define FRICTION_COEFFICIENT 1
#define GRAVITATIONAL_ACCELARATION 9.8

#define NUM_PARTICLES 8
#define PARTICLE_DENSITY 25
#define MAX_RADIUS 50

typedef struct {
    double x, y;
    double vx, vy;
    double radius;
    double mass;
} Particle;

typedef struct {
    Particle* data;
    size_t count;
} ParticleSystem;

/* --- Function declarations --- */

ParticleSystem InitParticleSystem(size_t count);
void DestroyParticleSystem(ParticleSystem* ps);

void UpdateParticleSystem(ParticleSystem* ps);
void DrawParticleSystem(const ParticleSystem* ps, Color color);

void Increment(Particle* p);
void WallCollision(Particle* p);
void ParticleCollision(ParticleSystem *ps);

/* --- Main --- */

int main(void) {
    InitWindow(WIDTH, HEIGHT, "Particle Simulation");
    SetTargetFPS(FPS);

    srand((unsigned)time(NULL));

    ParticleSystem ps = InitParticleSystem(NUM_PARTICLES);

    while (!WindowShouldClose()) {
        UpdateParticleSystem(&ps);

        BeginDrawing();
            ClearBackground(BLACK);
            DrawParticleSystem(&ps, YELLOW);
            DrawFPS(10, 10);
        EndDrawing();
    }

    DestroyParticleSystem(&ps);
    CloseWindow();
    return 0;
}

/* --- Implementation --- */

ParticleSystem InitParticleSystem(size_t count) {
    ParticleSystem ps = {0};

    ps.data = malloc(count * sizeof *ps.data);
    if (!ps.data) {
        fprintf(stderr, "Failed to allocate particles\n");
        exit(EXIT_FAILURE);
    }

    ps.count = count;

    for (size_t i = 0; i < count; ++i) {
        double radius = GetRandomValue(MAX_RADIUS / 4, MAX_RADIUS);
        double x = GetRandomValue(radius, WIDTH - radius);
        double y = GetRandomValue(radius, HEIGHT - radius);
        double vx = GetRandomValue(-30, 30);
        double vy = GetRandomValue(-30, 30);
        double mass = PARTICLE_DENSITY * PI * radius * radius;

        ps.data[i] = (Particle){
            .x = x,
            .y = y,
            .vx = vx,
            .vy = vy,
            .radius = radius,
            .mass = mass
        };
    }

    return ps;
}

void DestroyParticleSystem(ParticleSystem* ps) {
    free(ps->data);
    ps->data = NULL;
    ps->count = 0;
}

void UpdateParticleSystem(ParticleSystem* ps) {
    for (size_t i = 0; i < ps->count; ++i) {
        Increment(&ps->data[i]);
        WallCollision(&ps->data[i]);
        ParticleCollision(ps);
    }
}

void DrawParticleSystem(const ParticleSystem* ps, Color color) {
    for (size_t i = 0; i < ps->count; ++i) {
        DrawCircle(
            (int)ps->data[i].x,
            (int)ps->data[i].y,
            (float)ps->data[i].radius,
            color
        );
    }
}

void Increment(Particle* p) {
    p->x += p->vx;
    p->y += p->vy;
}

void WallCollision(Particle* p) {
    if (p->x - p->radius <= 0 ) {
        p->x = p->radius;
        p->vx *= -FRICTION_COEFFICIENT;
    }

    if (p->x + p->radius > WIDTH) {
        p->x = WIDTH - p->radius;
        p->vx *= -FRICTION_COEFFICIENT;
    }

    if (p->y - p->radius <= 0) {
        p->y = p->radius;
        p->vy *= -FRICTION_COEFFICIENT;
    }

    if (p->y + p->radius >= HEIGHT) {
        p->y = HEIGHT - p->radius;
        p->vy *= -FRICTION_COEFFICIENT;
    }
}

void ParticleCollision(ParticleSystem* ps) {
    double temp_ix, temp_iy;
    double temp_jx, temp_jy;
    double mass_temp0, mass_temp1;
    for (size_t i = 0 ; i < ps->count - 1 ; ++i) {
        for (size_t j = i + 1; j < ps->count ; ++j) {

            if (!CheckCollisionCircles(
                (Vector2){ps->data[i].x, ps->data[i].y},
                ps->data[i].radius,
                (Vector2) {ps->data[j].x , ps->data[j].y},
                ps->data[j].radius)
            ) {
                continue;
            }

            temp_ix = ps->data[i].vx;
            temp_iy = ps->data[i].vy;
            temp_jx = ps->data[j].vx;
            temp_jy = ps->data[j].vy;

            mass_temp0 = ((ps->data[i].mass - ps->data[j].mass) / (ps->data[i].mass + ps->data[j].mass));
            mass_temp1 = 2 * (ps->data[j].mass / (ps->data[i].mass + ps->data[j].mass));
            
            ps->data[i].vx = mass_temp0 * temp_ix + mass_temp1 * temp_jx;
            ps->data[i].vy = mass_temp0 * temp_iy + mass_temp1 * temp_jy;

            mass_temp0 = 2 * (ps->data[i].mass / (ps->data[i].mass + ps->data[j].mass));
            mass_temp1 = ((ps->data[j].mass - ps->data[i].mass) / (ps->data[i].mass + ps->data[j].mass));

            ps->data[j].vx = mass_temp0 * temp_ix + mass_temp1 * temp_jx;
            ps->data[j].vy = mass_temp0 * temp_iy + mass_temp1 * temp_jy;
        }
    }
}