/*
** EPITECH PROJECT, 2026
** init
** File description:
** ok
*/

#include "../include/my.h"

int init_window(game_t *game)
{
    sfVideoMode mode = {1344, 768, 32};

    game->window = sfRenderWindow_create(
        mode, "My world", sfDefaultStyle, NULL);
    if (game->window == NULL)
        return 84;
    sfRenderWindow_setFramerateLimit(game->window, 60);
    return 0;
}

static void init_game_values(game_t *game)
{
    game->area.left = 0;
    game->area.top = 0;
    game->zoom = 1.0f;
    game->left_click = 0;
    game->right_click = 0;
    game->rotation = 45.0f;
    game->sel_x = -1;
    game->sel_y = -1;
    game->current_mode = NONE;
    game->clock = sfClock_create();
    game->toolbar_size = (sfVector2f){1344.0f, 125.0f};
    game->toolbar_position = (sfVector2f){0.0f, 0.0f};
}

static int init_all_buttons(game_t *game)
{
    game->btn_select = malloc(sizeof(button_t));
    game->btn_up = malloc(sizeof(button_t));
    game->btn_down = malloc(sizeof(button_t));
    game->btn_reset = malloc(sizeof(button_t));
    game->btn_reset_all = malloc(sizeof(button_t));
    if (!game->btn_select || !game->btn_up || !game->btn_down ||
        !game->btn_reset || !game->btn_reset_all)
        return 84;
    if (init_button_assets_select(game->btn_select) == 84 ||
        init_button_assets_up(game->btn_up) == 84 ||
        init_button_assets_down(game->btn_down) == 84 ||
        init_button_assets_reset(game->btn_reset) == 84 ||
        init_button_assets_reset_all(game->btn_reset_all) == 84)
        return 84;
    return 0;
}

static int init_music(game_t *game)
{
    game->music = sfMusic_createFromFile("asset/music.mp3");
    if (!game->music)
        return 84;
    sfMusic_setLoop(game->music, sfTrue);
    sfMusic_setVolume(game->music, 50);
    sfMusic_play(game->music);
    return 0;
}

static int init_assets_ui(game_t *game)
{
    game->background_texture = sfTexture_createFromFile("asset/fond.png", NULL);
    game->tile_texture_grass = sfTexture_createFromFile
        ("asset/grass.png", NULL);
    game->tile_texture_dirt = sfTexture_createFromFile("asset/dirt.png", NULL);
    game->tile_texture_rock = sfTexture_createFromFile("asset/rock.png", NULL);
    game->tile_texture_lava = sfTexture_createFromFile("asset/lava.jpg", NULL);
    game->toolbar = sfRectangleShape_create();
    if (!game->background_texture || !game->toolbar)
        return 84;
    sfRectangleShape_setSize(game->toolbar, game->toolbar_size);
    sfRectangleShape_setPosition(game->toolbar, game->toolbar_position);
    sfRectangleShape_setFillColor(game->toolbar, (sfColor){255, 255, 255, 235});
    return 0;
}

int init_game(game_t *game)
{
    if (init_window(game) == 84)
        return 84;
    init_game_values(game);
    if (init_all_buttons(game) == 84)
        return 84;
    if (init_music(game) == 84)
        return 84;
    if (init_assets_ui(game) == 84)
        return 84;
    return 0;
}
