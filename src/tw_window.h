#pragma once

#include <SDL2/SDL.h>
#include <stdlib.h>
#include <stdio.h>
#include "tw_constants.h"

typedef struct tw_window tw_window;
typedef struct tw_camera tw_camera;

typedef void (*tw_init_cb)(tw_window*);
typedef void (*tw_event_cb)(tw_window*, SDL_Event*);
typedef void (*tw_update_cb)(tw_window*);
typedef void (*tw_render_cb)(tw_window*);
typedef void (*tw_cleanup_cb)(tw_window*);

typedef struct tw_window
{
    SDL_Window* window;
    SDL_Renderer* renderer;
    int width;
    int height;
    const char* title;
    tw_init_cb on_init;
    tw_event_cb on_event;
    tw_update_cb on_update;
    tw_render_cb on_render;
    tw_cleanup_cb on_cleanup;
    tw_camera* camera;
    int running;
} tw_window;

tw_window* tw_window_create(int width, int height, const char* title);

tw_window* tw_window_create(int width, int height, const char* title)
{
    tw_window* w = (tw_window*)malloc(sizeof(tw_window));
    if (!w) return NULL;
    
    w->width = width;
    w->height = height;
    w->title = title;
    w->running = 0;
    w->on_init = NULL;
    w->on_event = NULL;
    w->on_update = NULL;
    w->on_render = NULL;
    w->on_cleanup = NULL;
    w->camera = NULL;
    
    if (SDL_CreateWindowAndRenderer(width, height, SDL_WINDOW_SHOWN, &w->window, &w->renderer) != 0)
    {
        fprintf(stderr, "SDL_CreateWindowAndRenderer error: %s\n", SDL_GetError());
        free(w);
        return NULL;
    }
    SDL_SetWindowTitle(w->window, title);
    return w;
}

void tw_window_set_callbacks(tw_window* w, tw_init_cb init, tw_event_cb event, tw_update_cb update, tw_render_cb render, tw_cleanup_cb cleanup)
{
    if (!w) return;
    w->on_init = init;
    w->on_event = event;
    w->on_update = update;
    w->on_render = render;
    w->on_cleanup = cleanup;
}

void tw_window_run(tw_window* w)
{
    if (!w) return;
    w->running = 1;
    
    if (w->on_init) w->on_init(w);

    SDL_Event e;
    while (w->running)
    {
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT) w->running = 0;
            if (w->on_event) w->on_event(w, &e);
        }

        if (w->on_update)
            w->on_update(w);

        if (w->on_render)
        {
            SDL_SetRenderDrawColor(w->renderer, 0, 0, 0, 255);
            SDL_RenderClear(w->renderer);
            w->on_render(w);
            SDL_RenderPresent(w->renderer);
        }
        SDL_Delay(TW_DEFAULT_FPS);
    }

    if (w->on_cleanup) w->on_cleanup(w);
}

void tw_window_destroy(tw_window* w)
{
    if (!w) return;
    SDL_DestroyRenderer(w->renderer);
    SDL_DestroyWindow(w->window);
    if (w->camera) tw_camera_destroy(w->camera);
    free(w);
}
