#include "tw_main.h"

float player_x = 100.0f, player_y = 100.0f;
float player_speed = 200.0f; 
tw_texture* player_texture = NULL;

void init(tw_window* w)
{
    tw_input_init();
    tw_texture_system_init();
    w->camera = tw_camera_create(w->width, w->height);
    player_texture = tw_texture_create_solid(w->renderer, 32, 32, 0, 255, 0, 255);
}

void handle_event(tw_window* w, SDL_Event* e)
{
    tw_input_handle_event(e);
    if (e->type == SDL_KEYDOWN && e->key.keysym.sym == SDLK_ESCAPE)
        w->running = 0;
}

void update(tw_window* w)
{
    tw_input_update();
    
    float dt = 1.0f / 60.0f;
    
    if (tw_input_key_down(SDL_SCANCODE_W) || tw_input_key_down(SDL_SCANCODE_UP))
        player_y -= player_speed * dt;
    if (tw_input_key_down(SDL_SCANCODE_S) || tw_input_key_down(SDL_SCANCODE_DOWN))
        player_y += player_speed * dt;
    if (tw_input_key_down(SDL_SCANCODE_A) || tw_input_key_down(SDL_SCANCODE_LEFT))
        player_x -= player_speed * dt;
    if (tw_input_key_down(SDL_SCANCODE_D) || tw_input_key_down(SDL_SCANCODE_RIGHT))
        player_x += player_speed * dt;
    
    if (w->camera)
    {
        tw_camera_set_position(w->camera, player_x - w->width/2, player_y - w->height/2);
    }
    
    if (tw_input_key_pressed(SDL_SCANCODE_Q))
        tw_camera_set_zoom(w->camera, w->camera->zoom * 0.8f);
    if (tw_input_key_pressed(SDL_SCANCODE_E))
        tw_camera_set_zoom(w->camera, w->camera->zoom * 1.25f);
}

void render(tw_window* w)
{
    SDL_SetRenderDrawColor(w->renderer, 100, 100, 100, 255);
    for (int i = -1000; i < 2000; i += 100)
    {
        for (int j = -1000; j < 2000; j += 100)
        {
            tw_camera_draw_rect(w->renderer, w->camera, i, j, 50, 50);
        }
    }
    
    tw_camera_draw_texture(w->renderer, w->camera, player_texture, player_x, player_y);
}

void cleanup(tw_window* w)
{
    if (player_texture) tw_texture_destroy(player_texture);
    tw_texture_system_cleanup();
    tw_input_cleanup();
}

int main(int argc, char** argv)
{
    tw_sdl_init();
    
    tw_window* w = tw_window_create(800, 600, "Tumbleweed Engine");
    if (!w)
    {
        tw_sdl_quit();
        return TW_EXIT_FAILURE;
    }
    
    tw_window_set_callbacks(w, init, handle_event, update, render, cleanup);
    tw_window_run(w);
    tw_window_destroy(w);
    
    tw_sdl_quit();
    return 0;
}
