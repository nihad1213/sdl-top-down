#pragma once

#include <SDL3/SDL.h>

typedef enum {
    MENU_ACTION_NONE,
    MENU_ACTION_PLAY,
    MENU_ACTION_QUIT
} MenuAction;

typedef struct{
    SDL_FRect play_button;
    SDL_FRect quit_button;
    float mouse_x;
    float mouse_y;
} Menu;

void menu_init(Menu *menu);
MenuAction menu_handle_event(Menu *menu, const SDL_Event *event);
void menu_draw(const Menu *menu, SDL_Renderer *renderer);