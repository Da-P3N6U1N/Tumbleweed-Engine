#pragma once

#include <SDL2/SDL.h>
#include <stdbool.h>
#include "tw_constants.h"

bool tw_sdl_init()
{
    if (SDL_Init(SDL_INIT_EVERYTHING) != 0) 
    {
        fprintf(stderr, "SDL_Init error: %s\n", SDL_GetError());
        return TW_EXIT_FAILURE;
    }

    return TW_EXIT_SUCCESS;
}

void tw_sdl_quit()
{
    SDL_Quit();
}