#include "camera.h"
#include "config.h"

#include <math.h>

static float clampf(float v, float lo, float hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

void camera_center_on(Camera *camera, float world_x, float world_y) {
    camera->x = roundf(clampf(world_x - LOGICAL_W / 2.0f, 0.0f, (float)(WORLD_W - LOGICAL_W)));
    camera->y = roundf(clampf(world_y - LOGICAL_H / 2.0f, 0.0f, (float)(WORLD_H - LOGICAL_H)));
}