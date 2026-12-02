#include "tilemap.h"

#include <math.h>
#include <stdlib.h>
#include <SDL3/SDL_log.h>
#include <SDL3_image/SDL_image.h>

static const char *TILE_FILES[TILE_COUNT] = {
    [TILE_DIRT0]      = ASSET_ROOT "Terrain Variations/Zombie-Tileset---_0077_Capa-78.png",
    [TILE_DIRT1]      = ASSET_ROOT "Terrain Variations/Zombie-Tileset---_0078_Capa-79.png",
    [TILE_DIRT2]      = ASSET_ROOT "Terrain Variations/Zombie-Tileset---_0079_Capa-80.png",
    [TILE_DIRT3]      = ASSET_ROOT "Terrain Variations/Zombie-Tileset---_0080_Capa-81.png",
    [TILE_PATH_H]     = ASSET_ROOT "Modular Terrain Path/Zombie-Tileset---_0067_Capa-68.png",
    [TILE_PATH_V]     = ASSET_ROOT "Modular Terrain Path/Zombie-Tileset---_0068_Capa-69.png",
    [TILE_PATH_CROSS] = ASSET_ROOT "Modular Terrain Path/Zombie-Tileset---_0066_Capa-67.png",
    [TILE_WALL]       = ASSET_ROOT "Terrain wall/Zombie-Tileset---_0064_Capa-65.png",
    [TILE_BUSH]       = ASSET_ROOT "Grass with Flowers/Zombie-Tileset---_0117_Capa-118.png",
    [TILE_TREE]       = ASSET_ROOT "Trees/Zombie-Tileset---_0134_Capa-135.png",
};

static bool tile_is_solid(int tile) {
    return tile == TILE_WALL || tile == TILE_BUSH || tile == TILE_TREE;
}

static unsigned hash2(int x, int y) {
    unsigned h = (unsigned)x * 374761393u + (unsigned)y * 668265263u;
    h = (h ^ (h >> 13)) * 1274126177u;
    return h ^ (h >> 16);
}

static void tilemap_generate(Tilemap *map) {
    for (int y = 0; y < MAP_H; y++) {
        for (int x = 0; x < MAP_W; x++) {
            unsigned g = hash2(x, y) % 10;
            int t = (g < 5) ? TILE_DIRT0 : (g < 8) ? TILE_DIRT1 : (g < 9) ? TILE_DIRT2 : TILE_DIRT3;

            bool on_h_path = (y == SPAWN_TY);
            bool on_v_path = (x == SPAWN_TX);
            int dx = x - SPAWN_TX, dy = y - SPAWN_TY;
            bool near_spawn = (dx * dx + dy * dy) < 16;

            unsigned o = hash2(x + 101, y + 57) % 100;
            if (!on_h_path && !on_v_path && !near_spawn) {
                if (o < 5)      t = TILE_BUSH;
                else if (o < 8) t = TILE_TREE;
            }

            if (on_h_path && on_v_path) t = TILE_PATH_CROSS;
            else if (on_h_path)         t = TILE_PATH_H;
            else if (on_v_path)         t = TILE_PATH_V;

            if (x == 0 || y == 0 || x == MAP_W - 1 || y == MAP_H - 1) t = TILE_WALL;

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
        SDL_SetTextureScaleMode(map->tiles[i], SDL_SCALEMODE_NEAREST);
    }

    tilemap_generate(map);
    return map;
}

void tilemap_draw(const Tilemap *map, SDL_Renderer *renderer, const Camera *camera) {
    int x0 = (int)floorf(camera->x / TILE_PX);
    int y0 = (int)floorf(camera->y / TILE_PX);
    int x1 = (int)floorf((camera->x + LOGICAL_W - 1) / TILE_PX);
    int y1 = (int)floorf((camera->y + LOGICAL_H - 1) / TILE_PX);

    for (int y = y0; y <= y1; y++) {
        for (int x = x0; x <= x1; x++) {
            if (x < 0 || y < 0 || x >= MAP_W || y >= MAP_H) continue;
            SDL_FRect dst = {
                (float)(x * TILE_PX) - camera->x,
                (float)(y * TILE_PX) - camera->y,
                TILE_PX, TILE_PX
            };
            SDL_RenderTexture(renderer, map->tiles[map->cells[y][x]], NULL, &dst);
        }
    }
}

bool tilemap_is_blocked(const Tilemap *map, const SDL_FRect *box) {
    int x0 = (int)floorf(box->x / TILE_PX);
    int y0 = (int)floorf(box->y / TILE_PX);
    int x1 = (int)floorf((box->x + box->w - 0.01f) / TILE_PX);
    int y1 = (int)floorf((box->y + box->h - 0.01f) / TILE_PX);

    for (int y = y0; y <= y1; y++) {
        for (int x = x0; x <= x1; x++) {
            if (x < 0 || y < 0 || x >= MAP_W || y >= MAP_H) return true;
            if (tile_is_solid(map->cells[y][x])) return true;
        }
    }
    return false;
}

void tilemap_destroy(Tilemap *map) {
    if (!map) return;
    for (int i = 0; i < TILE_COUNT; i++) {
        if (map->tiles[i]) SDL_DestroyTexture(map->tiles[i]);
    }
    free(map);
}