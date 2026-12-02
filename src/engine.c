#include "engine.h"

#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>

Engine *engine_init(const char *title, int width, int height, SDL_WindowFlags flags) {
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
        SDL_Log("Failed to initialize SDL: %s", SDL_GetError());
        return NULL;
    }

    Engine *engine = calloc(1, sizeof(Engine));
    if (engine == NULL) {
        SDL_Log("Failed to allocate memory");
        SDL_Quit();
        return NULL;
    }

    engine->title = title;

    engine->window = create_window(title, width, height, flags);
    if (engine->window == NULL) goto fail;

    engine->map = tilemap_create(engine->window->renderer);
    if (engine->map == NULL) goto fail;

    float spawn_x = SPAWN_TX * TILE_PX + TILE_PX / 2.0f;
    float spawn_y = (SPAWN_TY + 1) * TILE_PX - 4.0f;
    engine->player = player_create(engine->window->renderer, spawn_x, spawn_y);
    if (engine->player == NULL) goto fail;

    input_init(&engine->input);
    menu_init(&engine->menu);
    camera_center_on(&engine->camera, engine->player->x, engine->player->y);

    engine->state = STATE_MENU;
    engine->is_running = true;
    return engine;

fail:
    engine_shutdown(engine);
    return NULL;
}

static void engine_handle_event(Engine *engine, SDL_Event *event) {
    SDL_ConvertEventToRenderCoordinates(engine->window->renderer, event);

    input_handle_event(&engine->input, event);

    if (event->type == SDL_EVENT_QUIT) {
        engine->is_running = false;
        return;
    }

    if (event->type == SDL_EVENT_KEY_DOWN && event->key.key == SDLK_ESCAPE) {
        if (engine->state == STATE_PLAYING) engine->state = STATE_MENU;
        else engine->is_running = false;
        return;
    }

    if (engine->state == STATE_MENU) {
        switch (menu_handle_event(&engine->menu, event)) {
            case MENU_ACTION_PLAY: engine->state = STATE_PLAYING; break;
            case MENU_ACTION_QUIT: engine->is_running = false;    break;
            default: break;
        }
    }
}

static void engine_update(Engine *engine, float dt) {
    if (engine->state != STATE_PLAYING) return;

    input_update(&engine->input);
    player_update(engine->player, &engine->input, engine->map, dt);
    camera_center_on(&engine->camera, engine->player->x, engine->player->y - 16.0f);
}

static void draw_hud(SDL_Renderer *r) {
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(r, 0, 0, 0, 140);
    SDL_FRect bar = { 0, 0, LOGICAL_W, 18 };
    SDL_RenderFillRect(r, &bar);
    SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
    SDL_RenderDebugText(r, 6, 5, "WASD / ARROWS / LEFT STICK: MOVE    ESC: MENU");
}

static void engine_render(Engine *engine) {
    SDL_Renderer *r = engine->window->renderer;

    SDL_SetRenderDrawColor(r, 20, 20, 25, 255);
    SDL_RenderClear(r);

    tilemap_draw(engine->map, r, &engine->camera);
    player_draw(engine->player, r, &engine->camera);

    if (engine->state == STATE_MENU) menu_draw(&engine->menu, r);
    else                             draw_hud(r);

    SDL_RenderPresent(r);
}

void engine_run(Engine *engine) {
    if (!engine || !engine->window || !engine->window->window) {
        return;
    }

    SDL_Event event;
    Uint64 last_title_update = SDL_GetTicks();
    Uint64 last_frame_ns = SDL_GetTicksNS();
    Uint32 frames = 0;
    char title_buf[256];

    while (engine->is_running) {
        while (SDL_PollEvent(&event)) {
            engine_handle_event(engine, &event);
        }

        Uint64 now_ns = SDL_GetTicksNS();
        float dt = (float)(now_ns - last_frame_ns) / 1000000000.0f;
        last_frame_ns = now_ns;
        if (dt > 0.05f) dt = 0.05f;

        engine_update(engine, dt);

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

        engine_render(engine);
    }
}

void engine_shutdown(Engine *engine) {
    if (!engine) {
        return;
    }

    input_shutdown(&engine->input);

    player_destroy(engine->player);
    tilemap_destroy(engine->map);
    destroy_window(engine->window);

    engine->is_running = false;
    free(engine);
    SDL_Quit();
}