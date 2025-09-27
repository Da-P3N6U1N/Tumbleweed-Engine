#pragma once

#include <SDL2/SDL.h>
#include "tw_texture.h"

typedef struct tw_camera
{
    float x, y;
    int viewport_width, viewport_height;
    float zoom;
} tw_camera;

tw_camera* tw_camera_create(int viewport_width, int viewport_height)
{
    tw_camera* cam = (tw_camera*)malloc(sizeof(tw_camera));
    if (!cam) return NULL;
    
    cam->x = 0.0f;
    cam->y = 0.0f;
    cam->viewport_width = viewport_width;
    cam->viewport_height = viewport_height;
    cam->zoom = 1.0f;
    
    return cam;
}

void tw_camera_set_position(tw_camera* camera, float x, float y)
{
    if (!camera) return;
    camera->x = x;
    camera->y = y;
}

void tw_camera_move(tw_camera* camera, float dx, float dy)
{
    if (!camera) return;
    camera->x += dx;
    camera->y += dy;
}

void tw_camera_set_zoom(tw_camera* camera, float zoom)
{
    if (!camera) return;
    if (zoom > 0.0f)
        camera->zoom = zoom;
}

void tw_camera_world_to_screen(tw_camera* camera, float world_x, float world_y, int* screen_x, int* screen_y)
{
    if (!camera || !screen_x || !screen_y) return;
    
    *screen_x = (int)((world_x - camera->x) * camera->zoom);
    *screen_y = (int)((world_y - camera->y) * camera->zoom);
}

void tw_camera_screen_to_world(tw_camera* camera, int screen_x, int screen_y, float* world_x, float* world_y)
{
    if (!camera || !world_x || !world_y) return;
    
    *world_x = (screen_x / camera->zoom) + camera->x;
    *world_y = (screen_y / camera->zoom) + camera->y;
}

void tw_camera_draw_texture(SDL_Renderer* renderer, tw_camera* camera, tw_texture* texture, float world_x, float world_y)
{
    if (!renderer || !camera || !texture) return;
    
    int screen_x, screen_y;
    tw_camera_world_to_screen(camera, world_x, world_y, &screen_x, &screen_y);
    
    int scaled_width = (int)(texture->width * camera->zoom);
    int scaled_height = (int)(texture->height * camera->zoom);
    
    if (screen_x + scaled_width >= 0 && screen_x < camera->viewport_width &&
        screen_y + scaled_height >= 0 && screen_y < camera->viewport_height)
    {
        tw_texture_draw_scaled(renderer, texture, screen_x, screen_y, scaled_width, scaled_height);
    }
}

void tw_camera_draw_rect(SDL_Renderer* renderer, tw_camera* camera, float world_x, float world_y, int width, int height)
{
    if (!renderer || !camera) return;
    
    int screen_x, screen_y;
    tw_camera_world_to_screen(camera, world_x, world_y, &screen_x, &screen_y);
    
    int scaled_width = (int)(width * camera->zoom);
    int scaled_height = (int)(height * camera->zoom);
    
    SDL_Rect rect = { screen_x, screen_y, scaled_width, scaled_height };
    SDL_RenderFillRect(renderer, &rect);
}

void tw_camera_destroy(tw_camera* camera)
{
    if (camera) {
        free(camera);
    }
}