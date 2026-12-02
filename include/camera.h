#pragma once

typedef struct {
    float x;
    float y;
} Camera;

void camera_center_on(Camera *camera, float world_x, float world_y);