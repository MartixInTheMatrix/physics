#include "./obj.h"

void render_force(SDL_Renderer* renderer, Force* force) {
    float endX = force->x + force->norme * sinf(force->angle); 
    float endY = force->y + force->norme * cosf(force->angle);
    if(force->conservative){
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    }else{
        SDL_SetRenderDrawColor(renderer, 120, 120, 0, 255);
    }

    // --- Ligne principale ---
    SDL_RenderDrawLine(renderer, force->x, force->y, (int)endX, (int)endY);

    // --- Tête de flèche (triangle) ---
    float headAngle = 0.5f;  // 30° en radians (π/6 ≈ 0.523)
    float wingX1 = endX - 5 * sinf(force->angle + headAngle);
    float wingY1 = endY - 5 * cosf(force->angle + headAngle);
    float wingX2 = endX - 5 * sinf(force->angle - headAngle);
    float wingY2 = endY - 5 * cosf(force->angle - headAngle);

    // Dessiner les ailes
    SDL_RenderDrawLine(renderer, (int)endX, (int)endY, (int)wingX1, (int)wingY1);
    SDL_RenderDrawLine(renderer, (int)endX, (int)endY, (int)wingX2, (int)wingY2);
    SDL_RenderDrawLine(renderer, (int)wingX1, (int)wingY1, (int)wingX2, (int)wingY2);  // Fermer le triangle
}

void print_forces(Force_list* forces) {
    Force_list* pt = forces;
    while (pt != NULL && pt->f != NULL) {
        printf("%f -> ", pt->f->norme);  // ⚠️ C'était `forces->f->norme` (bug)
        pt = pt->next;
    }
    printf("\n");
}

void add_force(Force_list* forces, Force force) {
    Force* new_force = malloc(sizeof(Force));
    *new_force = force;  // Copie la force dans un nouveau bloc alloué

    Force_list* pt = forces;
    if (pt->f == NULL) {
        pt->f = new_force;
    } else {
        while (pt->next != NULL) {
            pt = pt->next;
        }
        Force_list* l = malloc(sizeof(Force_list));
        l->f = new_force;
        l->next = NULL;
        pt->next = l;
    }
}

void free_forces(Force_list* forces) {
    if (forces == NULL) return;

    // Libère tous les maillons SAUF le premier (qu'on réutilise)
    Force_list* current = forces->next;
    while (current != NULL) {
        Force_list* next = current->next;
        if (current->f != NULL) free(current->f);  // Libère la force
        free(current);  // Libère le maillon
        current = next;
    }

    // Réinitialise le premier maillon
    if (forces->f != NULL) free(forces->f);
    forces->f = NULL;
    forces->next = NULL;
}

void render_forces(SDL_Renderer* renderer, Force_list* forces){
    print_forces(forces);
    Force_list* pt = forces;
    while(pt != NULL ){
        render_force(renderer, pt->f);
        pt = pt->next;
    }
    free_forces(forces);
}

