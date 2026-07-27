#include <stdlib.h>
#include <stdbool.h>

#include "./visuals/rendering.h"
#include "./objets/obj.h"


int main(void){
    SDL_Renderer* renderer;
    SDL_Window* window = init_sdl_window("Simulation de Physique", 600, 400, &renderer);

    double angle_rad = 10. * M_PI / 180.0;
    Spring* spring = create_spring(300, 100, 10, 100, 9.81, angle_rad, 3.0);
    Spring* spring2 = create_spring(300, 100, 10, 100, 9.81, angle_rad, 3.0);
    attach(spring, spring2);

    Force_list* forces = malloc(sizeof(forces));
    forces->f = NULL;
    forces->next = NULL;

    bool running = true;
    while(running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        
        spring_update(spring, 0.016f, forces); 
        spring_update(spring2, 0.016f, forces); 

        render_spring(renderer, spring);
        render_spring(renderer, spring2);

        render_forces(renderer, forces);
        SDL_RenderPresent(renderer);
    }
    cleanup_sdl(window, renderer);
    return 0;
}

