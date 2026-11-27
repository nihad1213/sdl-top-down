#pragma once

#include <SDL3/SDL_video.h>
#include <SDL3/SDL_render.h>
#include <SDL3_image/SDL_image.h>

typedef struct {
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *texture;
    int width;
    int height;
} Window;

