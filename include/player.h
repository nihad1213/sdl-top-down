#pragma once

#include <SDL3/SDL_render.h>
#include <stdbool.h>
#include "camera.h"
#include "input.h"
#include "tilemap.h"

#define PLAYER_FRAME_COUNT 9

typedef enum { 
    DIR_DOWN, 
    DIR_UP, 
    DIR_LEFT, 
    DIR_RIGHT 
} Direction;

typedef struct {
    SDL_Texture *frames[PLAYER_FRAME_COUNT];
    float x;
    float y;
    Direction facing;
    bool moving;
    float anim_time;
    int anim_index;
} Player;

Player *player_create(SDL_Renderer *renderer, float x, float y);
void player_update(Player *player, const Input *input, const Tilemap *map, float dt);
void player_draw(const Player *player, SDL_Renderer *renderer, const Camera *camera);
void player_destroy(Player *player);