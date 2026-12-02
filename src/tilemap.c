#include "tilemap.h"

#include <stdlib.h>
#include <SDL3/SDL_log.h>
#include <SDL3_image/SDL_image.h>

static const char *TILE_FILES[TILE_COUNT] = {
    // "assets/dirt0.png", "assets/dirt1.png", "assets/dirt2.png", "assets/dirt3.png",
    // "assets/path_h.png", "assets/path_v.png", "assets/path_cross.png",
};

static void tilemap_generate(Tilemap *map) {
    for (int y = 0; y < MAP_H; y++) {
        for (int x = 0; x < MAP_W; x++) {
            unsigned h = ((unsigned)x * 73856093u ^ (unsigned)y * 19349663u) % 10;
            int t = (h < 5) ? TILE_DIRT0 : (h < 8) ? TILE_DIRT1 : (h < 9) ? TILE_DIRT2 : TILE_DIRT3;

            if (x == 10 && y == 6) t = TILE_PATH_CROSS;
            else if (y == 6)       t = TILE_PATH_H;
            else if (x == 10)      t = TILE_PATH_V;

            map->cells[y][x] = t;
        }
    }
}

Tilemap *tilemap_create(SDL_Renderer *renderer) {
    Tilemap *map = calloc(1, sizeof(Tilemap));
    if (!map) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to allocate Tilemap");
        return NULL;
    }

    for (int i = 0; i < TILE_COUNT; i++) {
        map->tiles[i] = IMG_LoadTexture(renderer, TILE_FILES[i]);
        if (!map->tiles[i]) {
            SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Can't load %s: %s", TILE_FILES[i], SDL_GetError());
            tilemap_destroy(map);
            return NULL;
        }
        SDL_SetTextureScaleMode(map->tiles[i], SDL_SCALEMODE_NEAREST); // sharp pixel art
    }

    tilemap_generate(map);
    return map;
}

void tilemap_draw(const Tilemap *map, SDL_Renderer *renderer) {
    const float size = TILE_SIZE * TILE_SCALE;
    for (int y = 0; y < MAP_H; y++) {
        for (int x = 0; x < MAP_W; x++) {
            SDL_FRect dst = { x * size, y * size, size, size };
            SDL_RenderTexture(renderer, map->tiles[map->cells[y][x]], NULL, &dst);
        }
    }
}

void tilemap_destroy(Tilemap *map) {
    if (!map) return;
    for (int i = 0; i < TILE_COUNT; i++) {
        if (map->tiles[i]) SDL_DestroyTexture(map->tiles[i]);
    }
    free(map);
}