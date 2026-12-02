#pragma once

#include "window.h"
#include "tilemap.h"
#include "game.menu.h"
#include "input.h"
#include "player.h"
#include "camera.h"
#include <stdbool.h>

typedef enum {
    STATE_MENU,
    STATE_PLAYING
} GameState;

typedef struct {
    Window *window;
    Tilemap *map;
    Player *player;
    Camera camera;
    Input input;
    Menu menu;
    GameState state;
    const char* title;
    bool is_running;
} Engine;

Engine *engine_init(const char* title, int width, int height, SDL_WindowFlags flags);
void engine_run(Engine *engine);
void engine_shutdown(Engine *engine);