#pragma once

#include <SDL3/SDL_render.h>
#include "config.h"

typedef enum {
    TILE_DIRT0, TILE_DIRT1, TILE_DIRT2, TILE_DIRT3,
    TILE_PATH_H, TILE_PATH_V, TILE_PATH_CROSS,
    TILE_COUNT
} TileId;

typedef struct {
    SDL_Texture *tiles[TILE_COUNT];
    int cells[MAP_H][MAP_W];
} Tilemap;

Tilemap *tilemap_create(SDL_Renderer *renderer);
void tilemap_draw(const Tilemap *map, SDL_Renderer *renderer);
void tilemap_destroy(Tilemap *map);