#include "player.h"

#include <math.h>
#include <stdlib.h>
#include <SDL3/SDL_log.h>
#include <SDL3_image/SDL_image.h>

#define PLAYER_DIR ASSET_ROOT "Player Character Walking Animation Frames/"
#define ANIM_STEP_SECONDS 0.12f

static const char *FRAME_FILES[PLAYER_FRAME_COUNT] = {
    PLAYER_DIR "Zombie-Tileset---_0476_Capa-477.png",
    PLAYER_DIR "Zombie-Tileset---_0477_Capa-478.png",
    PLAYER_DIR "Zombie-Tileset---_0478_Capa-479.png",
    PLAYER_DIR "Zombie-Tileset---_0479_Capa-480.png",
    PLAYER_DIR "Zombie-Tileset---_0480_Capa-481.png",
    PLAYER_DIR "Zombie-Tileset---_0481_Capa-482.png",
    PLAYER_DIR "Zombie-Tileset---_0482_Capa-483.png",
    PLAYER_DIR "Zombie-Tileset---_0483_Capa-484.png",
    PLAYER_DIR "Zombie-Tileset---_0484_Capa-485.png",
};

static const int IDLE_DOWN = 0;
static const int IDLE_UP   = 6;
static const int WALK_DOWN[4] = { 0, 4, 0, 5 };
static const int WALK_UP[4]   = { 6, 7, 6, 8 };

Player *player_create(SDL_Renderer *renderer, float x, float y) {
    Player *player = calloc(1, sizeof(Player));
    if (!player) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to allocate Player");
        return NULL;
    }

    for (int i = 0; i < PLAYER_FRAME_COUNT; i++) {
        player->frames[i] = IMG_LoadTexture(renderer, FRAME_FILES[i]);
        if (!player->frames[i]) {
            SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Can't load %s: %s", FRAME_FILES[i], SDL_GetError());
            player_destroy(player);
            return NULL;
        }
        SDL_SetTextureScaleMode(player->frames[i], SDL_SCALEMODE_NEAREST);
    }

    player->x = x;
    player->y = y;
    player->facing = DIR_DOWN;
    return player;
}

static SDL_FRect feet_box(float x, float y) {
    SDL_FRect box = { x - 8.0f, y - 10.0f, 16.0f, 10.0f };
    return box;
}

static void try_move(Player *player, const Tilemap *map, float dx, float dy) {
    SDL_FRect box = feet_box(player->x + dx, player->y + dy);
    if (!tilemap_is_blocked(map, &box)) {
        player->x += dx;
        player->y += dy;
    }
}

void player_update(Player *player, const Input *input, const Tilemap *map, float dt) {
    float vx = input->move_x * PLAYER_SPEED;
    float vy = input->move_y * PLAYER_SPEED;

    player->moving = (vx != 0.0f || vy != 0.0f);

    if (player->moving) {
        if (fabsf(vx) > fabsf(vy)) player->facing = (vx > 0.0f) ? DIR_RIGHT : DIR_LEFT;
        else                       player->facing = (vy > 0.0f) ? DIR_DOWN  : DIR_UP;

        try_move(player, map, vx * dt, 0.0f);
        try_move(player, map, 0.0f, vy * dt);

        player->anim_time += dt;
        while (player->anim_time >= ANIM_STEP_SECONDS) {
            player->anim_time -= ANIM_STEP_SECONDS;
            player->anim_index = (player->anim_index + 1) % 4;
        }
    } else {
        player->anim_time = 0.0f;
        player->anim_index = 0;
    }
}

void player_draw(const Player *player, SDL_Renderer *renderer, const Camera *camera) {
    bool facing_up = (player->facing == DIR_UP);

    int frame;
    if (player->moving) frame = facing_up ? WALK_UP[player->anim_index] : WALK_DOWN[player->anim_index];
    else                frame = facing_up ? IDLE_UP : IDLE_DOWN;

    SDL_Texture *tex = player->frames[frame];
    float w = 0.0f, h = 0.0f;
    SDL_GetTextureSize(tex, &w, &h);
    w *= TILE_SCALE;
    h *= TILE_SCALE;

    float screen_x = player->x - camera->x;
    float screen_y = player->y - camera->y;

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 90);
    SDL_FRect shadow = { floorf(screen_x - 10.0f), floorf(screen_y - 4.0f), 20.0f, 6.0f };
    SDL_RenderFillRect(renderer, &shadow);

    SDL_FRect dst = { floorf(screen_x - w / 2.0f), floorf(screen_y - h), w, h };
    SDL_FlipMode flip = (player->facing == DIR_RIGHT) ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;
    SDL_RenderTextureRotated(renderer, tex, NULL, &dst, 0.0, NULL, flip);
}

void player_destroy(Player *player) {
    if (!player) return;
    for (int i = 0; i < PLAYER_FRAME_COUNT; i++) {
        if (player->frames[i]) SDL_DestroyTexture(player->frames[i]);
    }
    free(player);
}