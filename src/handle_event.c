/*
** EPITECH PROJECT, 2026
** handle event
** File description:
** delete debug commands later
*/
#include "../include/my.h"

static void handle_camera(game_t *game, sfEvent *event)
{
    if (event->key.code == sfKeyUp) {
        game->area.top += 20;
        printf("key up\n");
    }
    if (event->key.code == sfKeyDown) {
        game->area.top -= 20;
        printf("key down\n");
    }
    if (event->key.code == sfKeyLeft) {
        game->area.left += 20;
        printf("key left\n");
    }
    if (event->key.code == sfKeyRight) {
        game->area.left -= 20;
        printf("key right\n");
    }
}

static void handle_rotation_zoom(game_t *game, sfEvent *event)
{
    if (event->key.code == sfKeyA) {
        game->rotation -= 5.0f;
        printf("key A\n");
    }
    if (event->key.code == sfKeyE) {
        game->rotation += 5.0f;
        printf("key E\n");
    }
    if (event->key.code == sfKeyO) {
        game->zoom += 0.05f;
        printf("zoom in\n");
    }
    if (event->key.code == sfKeyK && game->zoom > 0.2f) {
        game->zoom -= 0.05f;
        printf("zoom out\n");
    }
}

void handle_commands(game_t *game, sfEvent *event)
{
    if (event->key.code == sfKeyEscape) {
        sfRenderWindow_close(game->window);
        printf("key escape\n");
    }
    handle_camera(game, event);
    handle_rotation_zoom(game, event);
}

static void handle_altitude_buttons(game_t *game, sfEvent *event,
    int d_map[MAX_X][MAX_Y])
{
    if (is_button_clicked(game->btn_up->shape, event)) {
        if (game->sel_x != -1)
            d_map[game->sel_y][game->sel_x] += 1;
    }
    if (is_button_clicked(game->btn_down->shape, event)) {
        if (game->sel_x != -1)
            d_map[game->sel_y][game->sel_x] -= 1;
    }
    if (is_button_clicked(game->btn_reset->shape, event)) {
        if (game->sel_x != -1)
            d_map[game->sel_y][game->sel_x] = 0;
    }
    if (is_button_clicked(game->btn_reset_all->shape, event)) {
        init_map(d_map);
        game->sel_x = -1;
        game->sel_y = -1;
    }
}

void handle_left_click(game_t *game, sfEvent *event,
    sfVector2f **map_2d, int d_map[MAX_X][MAX_Y])
{
    game->mouse_x = event->mouseButton.x;
    game->mouse_y = event->mouseButton.y;
    if (is_button_clicked(game->btn_select->shape, event)) {
        game->current_mode = SELECT;
        printf("mode SELECT\n");
        return;
    }
    handle_altitude_buttons(game, event, d_map);
    if (game->current_mode == SELECT &&
        !is_button_clicked(game->btn_up->shape, event) &&
        !is_button_clicked(game->btn_down->shape, event)) {
        modify_closest_point(game, map_2d);
    }
}

void handle_right_click(game_t *game, sfEvent *event,
    sfVector2f **map_2d, int d_map[MAX_X][MAX_Y])
{
    game->mouse_x = event->mouseButton.x;
    game->mouse_y = event->mouseButton.y;
    game->right_click = -1;
    modify_map(game, map_2d, d_map, 1);
}

static void handle_mouse_wheel_scroll(game_t *game, sfEvent *event)
{
    if (event->mouseWheelScroll.delta > 0)
        game->zoom += 0.05f;
    else if (event->mouseWheelScroll.delta < 0 && game->zoom > 0.2f)
        game->zoom -= 0.05f;
}

void handle_mouse(game_t *game, sfEvent *event,
    sfVector2f **map_2d, int d_map[MAX_X][MAX_Y])
{
    if (event->type == sfEvtMouseWheelScrolled)
        handle_mouse_wheel_scroll(game, event);
    if (event->type == sfEvtMouseButtonPressed &&
        event->mouseButton.button == sfMouseLeft)
        handle_left_click(game, event, map_2d, d_map);
    if (event->type == sfEvtMouseButtonPressed &&
        event->mouseButton.button == sfMouseRight)
        handle_right_click(game, event, map_2d, d_map);
}

void handle_events(game_t *game, sfEvent *event,
    sfVector2f **map_2d, int d_map[MAX_X][MAX_Y])
{
    while (sfRenderWindow_pollEvent(game->window, event)) {
        if (event->type == sfEvtClosed)
            sfRenderWindow_close(game->window);
        if (event->type == sfEvtKeyPressed)
            handle_commands(game, event);
        if (event->type == sfEvtMouseButtonPressed ||
            event->type == sfEvtMouseWheelScrolled)
            handle_mouse(game, event, map_2d, d_map);
    }
}
