#include "window.h"
#include "config.h"

#include <stdlib.h>
#include <SDL3/SDL_log.h>

Window *create_window(const char *title, int width, int height, SDL_WindowFlags flags) {
    Window *window = calloc(1, sizeof(Window));
    if (!window) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to allocate Window struct");
        return NULL;
    }

    window->height = height;
    window->width = width;

    if (!SDL_CreateWindowAndRenderer(title, width, height, flags, &window->window, &window->renderer)) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_CreateWindowAndRenderer failed: %s", SDL_GetError());
        destroy_window(window);
        return NULL;
    }

    SDL_SetRenderVSync(window->renderer, 1);
    SDL_SetRenderLogicalPresentation(window->renderer, LOGICAL_W, LOGICAL_H,
                                     SDL_LOGICAL_PRESENTATION_INTEGER_SCALE);
    return window;
}

void destroy_window(Window *window) {
    if (!window) {
        return;
    }
    if (window->renderer) SDL_DestroyRenderer(window->renderer);
    if (window->window)   SDL_DestroyWindow(window->window);
    free(window);
}