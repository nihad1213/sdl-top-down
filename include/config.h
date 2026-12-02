#pragma once

#define LOGICAL_W 640
#define LOGICAL_H 360

#define TILE_SIZE  16
#define TILE_SCALE 2
#define TILE_PX    (TILE_SIZE * TILE_SCALE)

#define MAP_W   60
#define MAP_H   40
#define WORLD_W (MAP_W * TILE_PX)
#define WORLD_H (MAP_H * TILE_PX)

#define SPAWN_TX 30
#define SPAWN_TY 20

#define PLAYER_SPEED 120.0f

#define ASSET_ROOT "assets/Zombie Apocalypse Tileset/Organized separated sprites/"