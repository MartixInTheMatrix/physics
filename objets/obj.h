#include <SDL2/SDL.h>
#include <stdbool.h>

#ifndef OBJ
#define OBJ

enum Type {
    PENDULE,
    SPRING
};

typedef struct {
    double x;
    double y;
    enum Type type;
    double length;
    double angle;
    double angular_velocity;
    double g;
} Pendule;

typedef struct Spring{
    double fixed_x; // coordonnées de fixation du ressort
    double fixed_y;
    double x; // coordonnées de la masse au bout
    double y;
    enum Type type;
    double k;
    double l0;
    double g;
    double m;
    double angle;
    double angular_velocity;
    double radial_velocity;
    struct Spring* attach;
} Spring;

typedef struct {
    Spring* spring;
    double angle;
    double norme;
    double x; // point d'application
    double y;
    bool conservative;
} Force;

typedef struct Force_list{
    Force* f;
    struct Force_list* next;
} Force_list;

void add_force(Force_list* forces, Force force);
void render_forces(SDL_Renderer* renderer, Force_list* forces);

Pendule* create_pendule(double x, double y, double length, double angle, double g, double m);
void pendule_update(Pendule* pendule, float dt);
void render_pendule(SDL_Renderer* renderer, Pendule* pendule);

Spring* create_spring(double x, double y, double k, double l0, double g, double angle, double m);
void spring_update(Spring* spring, float dt, Force_list* l);
void render_spring(SDL_Renderer* renderer, Spring* spring);
void attach(Spring* main, Spring* attach);

void render_forces(SDL_Renderer* renderer, Force_list* forces);


#endif