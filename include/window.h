#pragma once

#include <SDL3/SDL_video.h>
#include <SDL3/SDL_render.h>

typedef struct {
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *texture;
    int width;
    int height;
} Window;

Window *create_window(const char *title, int width, int height, SDL_WindowFlags flags/*, const char *bg_path*/);
void destroy_window(Window *window);
// void render_background(Window *game);