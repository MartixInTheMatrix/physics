#include <stdbool.h>
#include "./obj.h"
#include "../visuals/rendering.h"

Pendule* create_pendule(double x, double y, double length, double angle, double g) {
    Pendule* pendule = (Pendule*)malloc(sizeof(Pendule));
    if (!pendule) {
        return NULL; // Allocation failed
    }
    pendule->x = x;
    pendule->y = y;
    pendule->type = PENDULE;
    pendule->length = length;
    pendule->angle = angle;
    pendule->angular_velocity = 0.0;
    pendule->g = g;
    return pendule;
}

void pendule_update(Pendule* pendule, float dt) {
    // Update the angle and angular velocity using simple physics equations
    float angular_acceleration = -(pendule->g / pendule->length) * sin(pendule->angle);
    pendule->angular_velocity += angular_acceleration * dt;
    pendule->angle += pendule->angular_velocity * dt;
}

void render_pendule(SDL_Renderer* renderer, Pendule* pendule) {
    // Calculate the position of the pendulum bob
    double bob_x = pendule->x + pendule->length * sin(pendule->angle);
    double bob_y = pendule->y + pendule->length * cos(pendule->angle);

    // Draw the rod
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderDrawLine(renderer, (int)pendule->x, (int)pendule->y, (int)bob_x, (int)bob_y);

    // Draw the bob
    SDL_Rect bob_rect = {(int)(bob_x - 5), (int)(bob_y - 5), 10, 10};
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_RenderFillRect(renderer, &bob_rect);
}