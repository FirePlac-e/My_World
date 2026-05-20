/*
** EPITECH PROJECT, 2026
** destroy
** File description:
** ok
*/
#include "../include/my.h"

void destroy_button(game_t *game_loop)
{
    sfTexture_destroy(game_loop->btn_up->tex_idle);
    sfTexture_destroy(game_loop->btn_up->tex_hover);
    sfTexture_destroy(game_loop->btn_up->tex_click);
    sfRectangleShape_destroy(game_loop->btn_up->shape);
    free(game_loop->btn_up);
    sfTexture_destroy(game_loop->btn_down->tex_idle);
    sfTexture_destroy(game_loop->btn_down->tex_hover);
    sfTexture_destroy(game_loop->btn_down->tex_click);
    sfRectangleShape_destroy(game_loop->btn_down->shape);
    free(game_loop->btn_down);
}

void destroy_buttun_bis(game_t *game_loop)
{
    sfTexture_destroy(game_loop->btn_select->tex_idle);
    sfTexture_destroy(game_loop->btn_select->tex_hover);
    sfTexture_destroy(game_loop->btn_select->tex_click);
    sfRectangleShape_destroy(game_loop->btn_select->shape);
    free(game_loop->btn_select);
    sfTexture_destroy(game_loop->btn_reset->tex_idle);
    sfTexture_destroy(game_loop->btn_reset->tex_hover);
    sfTexture_destroy(game_loop->btn_reset->tex_click);
    sfRectangleShape_destroy(game_loop->btn_reset->shape);
    free(game_loop->btn_reset);
}

void destroy_buttun_bis_bis(game_t *game_loop)
{
    sfTexture_destroy(game_loop->btn_reset_all->tex_idle);
    sfTexture_destroy(game_loop->btn_reset_all->tex_hover);
    sfTexture_destroy(game_loop->btn_reset_all->tex_click);
    sfRectangleShape_destroy(game_loop->btn_reset_all->shape);
    free(game_loop->btn_reset_all);
}

void destroy(game_t *game)
{
    sfTexture_destroy(game->background_texture);
    sfTexture_destroy(game->tile_texture_grass);
    sfTexture_destroy(game->tile_texture_dirt);
    sfTexture_destroy(game->tile_texture_rock);
    sfTexture_destroy(game->tile_texture_lava);
    sfRectangleShape_destroy(game->toolbar);
    sfClock_destroy(game->clock);
    if (game->music) {
        sfMusic_stop(game->music);
        sfMusic_destroy(game->music);
    }
    sfRenderWindow_destroy(game->window);
}

void destroy_game(game_t *game)
{
    destroy(game);
    destroy_buttun_bis(game);
    destroy_buttun_bis_bis(game);
    destroy_button(game);
}
