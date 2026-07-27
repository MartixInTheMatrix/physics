#include "obj.h"

Spring* create_spring(double x, double y, double k, double l0, double g, double angle, double m) {
    Spring* spring = malloc(sizeof(Spring));
    spring->fixed_x = x;
    spring->fixed_y = y;
    spring->x = x;
    spring->y = y;
    spring->type = SPRING;
    spring->k = k;
    spring->l0 = l0;
    spring->g = g;
    spring->angle = angle;
    spring->angular_velocity = 0.0f;
    spring->radial_velocity = 0.0f;
    spring->m = m;
    spring->attach = NULL;
    return spring;
}

double l(Spring* spring){
    return sqrt(pow(spring->x - spring->fixed_x, 2) + pow(spring->y - spring->fixed_y, 2));
}

void spring_update(Spring* spring, float dt, Force_list* forces) {
    if(spring->attach != NULL){
        spring->fixed_x = spring->attach->x;
        spring->fixed_y = spring->attach->y;
    }

    double temp_l = l(spring);
    double force = -(spring->k*(temp_l - spring->l0));

    double r_acceleration = force/spring->m - cos(spring->angle)*spring->g;
    double t_acceleration = -(sin(spring->angle)*spring->g);
    printf("%f %f\n", spring->x, spring->y);

    spring->radial_velocity += r_acceleration * dt;
    temp_l += spring->radial_velocity * dt;

    spring->angular_velocity += t_acceleration * dt;
    spring->angle += spring->angular_velocity * dt;

    spring->x = sin(spring->angle)*temp_l + spring->fixed_x;
    spring->y = cos(spring->angle)*temp_l + spring->fixed_y;

    add_force(forces, (Force){.x=spring->x, .y=spring->y, .angle=0, .norme=spring->g*spring->m, .conservative=true});
    add_force(forces, (Force){.x=spring->x, .y=spring->y, .angle=spring->angle, .norme=-(spring->k*(temp_l - spring->l0)), .conservative=false});
    
}

void render_spring(SDL_Renderer* renderer, Spring* spring) {
    // Draw the rod
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderDrawLine(renderer, (int)spring->fixed_x, (int)spring->fixed_y, (int)spring->x, (int)spring->y);

    // Draw the bob
    SDL_Rect bob_rect = {(int)(spring->x - 5), (int)(spring->y - 5), 10, 10};
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_RenderFillRect(renderer, &bob_rect);

    // Draw fixation 
    SDL_Rect fixation_rect = {(int)(spring->fixed_x - 5), (int)(spring->fixed_y - 5), 10, 10};
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &fixation_rect);
}

void attach(Spring* main, Spring* a){
    a->attach = main;
}
