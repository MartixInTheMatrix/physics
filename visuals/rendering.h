#ifndef RENDERING_H
#define RENDERING_H

#include <SDL2/SDL.h>

SDL_Window* init_sdl_window(const char* title, int width, int height, SDL_Renderer** renderer);
void cleanup_sdl(SDL_Window* window, SDL_Renderer* renderer);

#endif