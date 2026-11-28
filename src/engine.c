#include "engine.h"

#include <SDL3/SDL.h>
#include <stdlib.h>

Engine* engine_init(const char* title, int width, int height, SDL_WindowFlags flags) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Failed to initialize SDL: %s", SDL_GetError());
        return NULL;
    }

    Engine *engine = (Engine*)calloc(1, sizeof(Engine));

    if (engine == NULL) {
        SDL_Log("Failed to allocate memory: %s", SDL_GetError());
        SDL_Quit();
        return NULL;
    }

    engine->window = create_window(title, width, height, flags);
    if (engine->window == NULL) {
        free(engine);
        SDL_Quit();
        return NULL;
    }

    engine->is_running = true;
    return engine;
}