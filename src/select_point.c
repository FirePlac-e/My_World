/*
** EPITECH PROJECT, 2026
** select point
** File description:
** ok
*/
#include "../include/my.h"

static float get_distance(sfVector2i *mouse, sfVector2f *point)
{
    float dx = mouse->x - point->x;
    float dy = mouse->y - point->y;

    return sqrtf(dx * dx + dy * dy);
}

static void draw_selected_point(sfRenderWindow *window, sfVector2f *point)
{
    sfCircleShape *circle = sfCircleShape_create();

    sfCircleShape_setRadius(circle, 8.0f);
    sfCircleShape_setFillColor(circle, sfColor_fromRGB(255, 50, 50));
    sfCircleShape_setOutlineColor(circle, sfWhite);
    sfCircleShape_setOutlineThickness(circle, 2.0f);
    sfCircleShape_setPosition(circle, (sfVector2f){point->x - 8.0f,
            point->y - 8.0f});
    sfRenderWindow_drawCircleShape(window, circle, NULL);
    sfCircleShape_destroy(circle);
}

static void update_select_point(update_ctx_t *ctx, int x, int y)
{
    sfVector2i mouse = sfMouse_getPositionRenderWindow(ctx->game->window);
    sfVector2f point = ctx->map_2d[y][x];
    float distance = get_distance(&mouse, &point);

    printf("mouse: %d %d | point: %.1f %.1f | dist: %.1f\n",
        mouse.x, mouse.y, point.x, point.y, distance);
    if (distance < 20.0f) {
        printf("POINT TOUCHE x:%d y:%d mode:%d\n", x, y, ctx->mode);
        ctx->d_map[y][x] += ctx->mode;
    }
}

void modify_map(game_t *game, sfVector2f **map_2d,
    int d_map[MAX_Y][MAX_X], int mode)
{
    update_ctx_t ctx = {game, map_2d, d_map, mode};

    for (int y = 0; y < MAX_Y; y++)
        for (int x = 0; x < MAX_X; x++)
            update_select_point(&ctx, x, y);
}

void draw_selected_points(game_t *game, sfVector2f **map_2d)
{
    sfVector2f point;

    if (game->sel_x == -1 || game->sel_y == -1)
        return;
    point = map_2d[game->sel_y][game->sel_x];
    draw_selected_point(game->window, &point);
}

static void check_point(closest_t *c, sfVector2f **map_2d, int x, int y)
{
    float dist = get_distance(&c->mouse, &map_2d[y][x]);

    if (dist < c->min_dist) {
        c->min_dist = dist;
        c->sel_x = x;
        c->sel_y = y;
    }
}

void modify_closest_point(game_t *game, sfVector2f **map_2d)
{
    closest_t c = {sfMouse_getPositionRenderWindow(game->window),
        9999.0f, -1, -1};

    for (int y = 0; y < MAX_Y; y++)
        for (int x = 0; x < MAX_X; x++)
            check_point(&c, map_2d, x, y);
    if (c.sel_x != -1 && c.min_dist < 30.0f) {
        game->sel_x = c.sel_x;
        game->sel_y = c.sel_y;
    }
}
