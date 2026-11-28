#include "window.h"

#include <stdlib.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_surface.h>

Window *create_window(const char *title, int width, int height, SDL_WindowFlags flags/*, const char *bg_path*/) {
    Window *window = calloc(1, sizeof(Window));
    if (!window) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to allocate Window struct");
        return NULL;
    }

    window->height = height;
    window->width = width;

    if (!SDL_CreateWindowAndRenderer(title, width, height, flags, &window->window, &window->renderer )) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_CreateWindowAndRenderer failed: %s", SDL_GetError());
        destroy_window(window);
        return NULL;
    }

    // TODO: Bg image logic

    return window;
}

void destroy_window(Window *window) {
    if (!window) {
        return;
    }

    if (window->renderer) {
        SDL_DestroyRenderer(window->renderer);
    }
    
    if (window->window) {
        SDL_DestroyWindow(window->window);
    }

    free(window);
}

// TODO:
// void render_background() {

// }