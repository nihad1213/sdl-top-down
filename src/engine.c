#include "engine.h"

#include <SDL3/SDL.h>
#include <stdlib.h>

Engine *engine_init(const char *title, int width, int height, SDL_WindowFlags flags) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Failed to initialize SDL: %s", SDL_GetError());
        return NULL;
    }

    Engine *engine = calloc(1, sizeof(Engine));
    if (engine == NULL) {
        SDL_Log("Failed to allocate memory: %s", SDL_GetError());
        SDL_Quit();
        return NULL;
    }

    engine->window = create_window(title, width, height, flags, NULL);
    if (engine->window == NULL) {
        free(engine);
        SDL_Quit();
        return NULL;
    }

    engine->is_running = true;
    return engine;
}

void engine_run(Engine *engine) {
    if (!engine || !engine->window) {
        return;
    }

    SDL_Event event;

    while (engine->is_running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                engine->is_running = false;
            }
        }

        SDL_SetRenderDrawColor(engine->window->renderer, 20, 20, 25, 255);
        SDL_RenderClear(engine->window->renderer);

        render_background(engine->window);

        SDL_RenderPresent(engine->window->renderer);
    }
}

void engine_shutdown(Engine *engine) {
    if (!engine) {
        return;
    }

    destroy_window(engine->window);
    engine->window = NULL;
    engine->is_running = false;

    free(engine);
    SDL_Quit();
}