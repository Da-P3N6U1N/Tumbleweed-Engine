#pragma once

#include <SDL2/SDL.h>
#include <stdbool.h>
#include <string.h>

#define TW_MAX_KEYS 512

typedef struct tw_input
{
    bool keys[TW_MAX_KEYS];
    bool keys_pressed[TW_MAX_KEYS];
    bool keys_released[TW_MAX_KEYS];
} tw_input;

static tw_input* g_input = NULL;

bool tw_input_init()
{
    if (g_input) return true;
    
    g_input = (tw_input*)malloc(sizeof(tw_input));
    if (!g_input) return false;
    
    memset(g_input->keys, 0, sizeof(g_input->keys));
    memset(g_input->keys_pressed, 0, sizeof(g_input->keys_pressed));
    memset(g_input->keys_released, 0, sizeof(g_input->keys_released));
    
    return true;
}

void tw_input_cleanup()
{
    if (g_input) 
    {
        free(g_input);
        g_input = NULL;
    }
}

void tw_input_update()
{
    if (!g_input) return;
    
    memset(g_input->keys_pressed, 0, sizeof(g_input->keys_pressed));
    memset(g_input->keys_released, 0, sizeof(g_input->keys_released));
}

void tw_input_handle_event(SDL_Event* e)
{
    if (!g_input) return;
    
    if (e->type == SDL_KEYDOWN && !e->key.repeat)
    {
        SDL_Scancode scancode = e->key.keysym.scancode;
        if (scancode < TW_MAX_KEYS)
        {
            if (!g_input->keys[scancode])
                g_input->keys_pressed[scancode] = true;
            g_input->keys[scancode] = true;
        }
    }
    else if (e->type == SDL_KEYUP)
    {
        SDL_Scancode scancode = e->key.keysym.scancode;
        if (scancode < TW_MAX_KEYS)
        {
            g_input->keys[scancode] = false;
            g_input->keys_released[scancode] = true;
        }
    }
}

bool tw_input_key_down(SDL_Scancode scancode)
{
    if (!g_input || scancode >= TW_MAX_KEYS) return false;
    return g_input->keys[scancode];
}

bool tw_input_key_pressed(SDL_Scancode scancode)
{
    if (!g_input || scancode >= TW_MAX_KEYS) return false;
    return g_input->keys_pressed[scancode];
}

bool tw_input_key_released(SDL_Scancode scancode)
{
    if (!g_input || scancode >= TW_MAX_KEYS) return false;
    return g_input->keys_released[scancode];
}