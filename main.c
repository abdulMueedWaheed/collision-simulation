#include <stdio.h>
#include <stdlib.h>
#include "raylib.h"

#define WIDTH 1600
#define HEIGHT 900
#define FPS 60

#define NUM_PARTICLES 8
#define PARTICLE_DENSITY 25 

typedef struct {
    double x, y;
    double vx, vy;
    double radius;
    double mass;  
} Particle;

Particle* InitParticles(void);
void DeleteParticles(Particle** particles);
void DrawParticles(Particle* particles, Color color);
void UpdateParticles(Particle* particles);

int main() {
    printf("Hello!\n");
    InitWindow(WIDTH, HEIGHT, "Particle Simulation >w<");
    SetTargetFPS(FPS);

    Particle* particles = InitParticles();
    
    while (!WindowShouldClose()) {
        BeginDrawing();
            DrawParticles(particles, YELLOW);
            UpdateParticles(particles);
            ClearBackground(BLACK);
        EndDrawing();
    }

    DeleteParticles(&particles);
    CloseWindow();
    return 0;
}

void DrawParticles(Particle* particles, Color color) {
    for (int i = 0 ; i < NUM_PARTICLES ; ++i) {
        DrawCircle(particles[i].x, particles[i].y, particles[i].radius, color);
    }
}

void UpdateParticles(Particle* particles){
    for (int i = 0 ; i < NUM_PARTICLES ; i++) {
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;

        // collision with the walls
        if (particles[i].x - particles[i].radius <= 0 || particles[i].x + particles[i].radius >= WIDTH)
            particles[i].vx *= -1;
        
        if (particles[i].y - particles[i].radius <= 0 || particles[i].y + particles[i].radius >= HEIGHT)
            particles[i].vy *= -1;

        // TODO: collision with other particles
        
    }

}

Particle* InitParticles(void) {
    Particle* particles = (Particle*) malloc(NUM_PARTICLES * sizeof(Particle));
    double x, y, mass, radius, vx, vy;
    
    for (int i = 0 ; i < NUM_PARTICLES ; ++i) {
        radius = abs(rand() % 20) + 5;
        x = abs(rand() % WIDTH);
        y = abs(rand() % HEIGHT);
        mass = PARTICLE_DENSITY * PI * radius * radius;
        vx = rand() % 25;
        vy = rand() % 30;
        
        particles[i] = (Particle) {
            x,
            y,
            vx,
            vy,
            radius,
            mass
        };
    }

    return particles;
}

void DeleteParticles(Particle** particles) {
    free(*particles);
}