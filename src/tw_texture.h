#pragma once

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct tw_texture
{
    SDL_Texture* texture;
    int width;
    int height;
} tw_texture;

bool tw_texture_system_init()
{
    int img_flags = IMG_INIT_PNG | IMG_INIT_JPG;
    if (!(IMG_Init(img_flags) & img_flags))
    {
        fprintf(stderr, "SDL_image could not initialize! SDL_image Error: %s\n", IMG_GetError());
        return false;
    }
    return true;
}

void tw_texture_system_cleanup()
{
    IMG_Quit();
}

tw_texture* tw_texture_load(SDL_Renderer* renderer, const char* path)
{
    if (!renderer || !path) return NULL;
    
    tw_texture* tex = (tw_texture*)malloc(sizeof(tw_texture));
    if (!tex) return NULL;
    
    SDL_Surface* loaded_surface = IMG_Load(path);
    if (!loaded_surface)
    {
        fprintf(stderr, "Unable to load image %s! SDL_image Error: %s\n", path, IMG_GetError());
        free(tex);
        return NULL;
    }
    
    tex->texture = SDL_CreateTextureFromSurface(renderer, loaded_surface);
    if (!tex->texture)
    {
        fprintf(stderr, "Unable to create texture from %s! SDL Error: %s\n", path, SDL_GetError());
        SDL_FreeSurface(loaded_surface);
        free(tex);
        return NULL;
    }
    
    tex->width = loaded_surface->w;
    tex->height = loaded_surface->h;
    
    SDL_FreeSurface(loaded_surface);
    return tex;
}

tw_texture* tw_texture_create_solid(SDL_Renderer* renderer, int width, int height, Uint8 r, Uint8 g, Uint8 b, Uint8 a)
{
    if (!renderer || width <= 0 || height <= 0) return NULL;
    
    tw_texture* tex = (tw_texture*)malloc(sizeof(tw_texture));
    if (!tex) return NULL;
    
    tex->texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, width, height);
    if (!tex->texture)
    {
        fprintf(stderr, "Unable to create texture! SDL Error: %s\n", SDL_GetError());
        free(tex);
        return NULL;
    }
    
    SDL_Texture* original_target = SDL_GetRenderTarget(renderer);
    SDL_SetRenderTarget(renderer, tex->texture);
    SDL_SetRenderDrawColor(renderer, r, g, b, a);
    SDL_RenderClear(renderer);
    SDL_SetRenderTarget(renderer, original_target);
    
    tex->width = width;
    tex->height = height;
    
    return tex;
}

void tw_texture_draw(SDL_Renderer* renderer, tw_texture* texture, int x, int y)
{
    if (!renderer || !texture || !texture->texture) return;
    
    SDL_Rect dest_rect = { x, y, texture->width, texture->height };
    SDL_RenderCopy(renderer, texture->texture, NULL, &dest_rect);
}

void tw_texture_draw_scaled(SDL_Renderer* renderer, tw_texture* texture, int x, int y, int width, int height)
{
    if (!renderer || !texture || !texture->texture) return;
    
    SDL_Rect dest_rect = { x, y, width, height };
    SDL_RenderCopy(renderer, texture->texture, NULL, &dest_rect);
}

void tw_texture_draw_part(SDL_Renderer* renderer, tw_texture* texture, 
                         int src_x, int src_y, int src_w, int src_h,
                         int dest_x, int dest_y, int dest_w, int dest_h)
{
    if (!renderer || !texture || !texture->texture) return;
    
    SDL_Rect src_rect = { src_x, src_y, src_w, src_h };
    SDL_Rect dest_rect = { dest_x, dest_y, dest_w, dest_h };
    SDL_RenderCopy(renderer, texture->texture, &src_rect, &dest_rect);
}

void tw_texture_destroy(tw_texture* texture)
{
    if (!texture) return;
    
    if (texture->texture)
        SDL_DestroyTexture(texture->texture);
    free(texture);
}