/*
** EPITECH PROJECT, 2026
** game loop
** File description:
** appeler draw_2d plus tard entre clear et display
*/
#include "../include/my.h"

static void draw_buttons(game_t *game)
{
    update_button(game->btn_select, game);
    update_button(game->btn_up, game);
    update_button(game->btn_down, game);
    update_button(game->btn_reset, game);
    update_button(game->btn_reset_all, game);
    sfRenderWindow_drawRectangleShape(game->window, game->btn_select->shape,
        NULL);
    sfRenderWindow_drawRectangleShape(game->window, game->btn_up->shape,
        NULL);
    sfRenderWindow_drawRectangleShape(game->window, game->btn_down->shape,
        NULL);
    sfRenderWindow_drawRectangleShape(game->window, game->btn_reset->shape,
        NULL);
    sfRenderWindow_drawRectangleShape(game->window, game->btn_reset_all->shape,
        NULL);
}

static void draw_game_elements(game_t *game, sfVector2f **map_2d,
    int d_map[MAX_X][MAX_Y], sfSprite *bg)
{
    sfRenderWindow_clear(game->window, sfBlack);
    sfRenderWindow_drawSprite(game->window, bg, NULL);
    draw_2d_map(game->window, map_2d, d_map, game);
    sfRenderWindow_drawRectangleShape(game->window, game->toolbar, NULL);
    draw_buttons(game);
    draw_selected_points(game, map_2d);
    sfRenderWindow_display(game->window);
}

void game_loop(game_t *game, int d_map[MAX_X][MAX_Y])
{
    sfEvent event;
    sfVector2f **map_2d = NULL;
    sfSprite *bg = sfSprite_create();

    sfSprite_setTexture(bg, game->background_texture, sfTrue);
    while (sfRenderWindow_isOpen(game->window)) {
        game->delta_time = sfTime_asSeconds(sfClock_restart(game->clock));
        map_2d = create_2d_map(d_map, game);
        handle_events(game, &event, map_2d, d_map);
        draw_game_elements(game, map_2d, d_map, bg);
        free_map(map_2d);
    }
    sfSprite_destroy(bg);
}
