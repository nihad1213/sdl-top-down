#include "engine.h"

#include <SDL3/SDL.h>
#include <stdio.h>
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

    engine->title = title;

    engine->window = create_window(title, width, height, flags);
    if (engine->window == NULL) {
        free(engine);
        SDL_Quit();
        return NULL;
    }

    engine->is_running = true;
    return engine;
}

void engine_run(Engine *engine) {
    if (!engine || !engine->window || !engine->window->window) {
        return;
    }

    SDL_Event event;
    Uint64 last_title_update = SDL_GetTicks();
    Uint32 frames = 0;
    char title_buf[256];

    while (engine->is_running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                engine->is_running = false;
            }
        }

        frames++;
        Uint64 now = SDL_GetTicks();
        Uint64 elapsed_ms = now - last_title_update;

        if (elapsed_ms >= 500) {
            double fps = (frames * 1000.0) / (double)elapsed_ms;
            snprintf(title_buf, sizeof(title_buf), "%s | FPS: %.1f", engine->title, fps);
            SDL_SetWindowTitle(engine->window->window, title_buf);

            frames = 0;
            last_title_update = now;
        }

        SDL_SetRenderDrawColor(engine->window->renderer, 20, 20, 25, 255);
        SDL_RenderClear(engine->window->renderer);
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