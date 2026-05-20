/*
** EPITECH PROJECT, 2026
** create map
** File description:
** ok
*/
#include "../include/my.h"

sfVector2f project_iso(int x, int y, int z, game_t *game)
{
    sfVector2f point;
    float angle = game->rotation * (PY / 180.0f);
    float scale = game->zoom * 64;

    point.x = (cos(angle) * x - cos(angle) * y) * scale
        + 300 - game->area.left;
    point.y = (sin(35 * PY / 180) * y + sin(35 * PY / 180) * x)
        * scale - z * 20 + 100 - game->area.top;
    return point;
}

sfVertexArray *create_line(sfVector2f *p1, sfVector2f *p2, float thickness)
{
    sfVertexArray *va = sfVertexArray_create();
    float dx = p2->x - p1->x;
    float dy = p2->y - p1->y;
    float len = sqrtf(dx * dx + dy * dy);
    float nx = -(dy / len) * (thickness / 2);
    float ny = (dx / len) * (thickness / 2);
    sfVertex v[4] = {
        {{p1->x + nx, p1->y + ny}, sfBlack, {0, 0}},
        {{p1->x - nx, p1->y - ny}, sfBlack, {0, 0}},
        {{p2->x - nx, p2->y - ny}, sfBlack, {0, 0}},
        {{p2->x + nx, p2->y + ny}, sfBlack, {0, 0}}
    };

    sfVertexArray_setPrimitiveType(va, sfQuads);
    for (int i = 0; i < 4; i++)
        sfVertexArray_append(va, v[i]);
    return va;
}

static void draw_vertical(sfRenderWindow *window, sfVector2f **map_2d,
    int i, int j)
{
    sfVector2f point1 = map_2d[j][i];
    sfVector2f point2 = map_2d[j + 1][i];
    sfVertexArray *line = create_line(&point1, &point2, 2.5);

    sfRenderWindow_drawVertexArray(window, line, NULL);
    sfVertexArray_destroy(line);
}

static void draw_horizontal(sfRenderWindow *window, sfVector2f **map_2d,
    int i, int j)
{
    sfVector2f point1 = map_2d[j][i];
    sfVector2f point2 = map_2d[j][i + 1];
    sfVertexArray *line = create_line(&point1, &point2, 2.5f);

    sfRenderWindow_drawVertexArray(window, line, NULL);
    sfVertexArray_destroy(line);
}

static void draw_cell(sfRenderWindow *window, sfVector2f **map_2d,
    int i, int j)
{
    if (j < MAX_Y - 1)
        draw_vertical(window, map_2d, i, j);
    if (i < MAX_X - 1)
        draw_horizontal(window, map_2d, i, j);
}

static sfTexture *get_tile_texture(game_t *game, int d_map[MAX_Y][MAX_X],
    int i, int j)
{
    float avg = (d_map[i][j] + d_map[i + 1][j] +
        d_map[i][j + 1] + d_map[i + 1][j + 1]) / 4.0f;

    if (avg < -4.0f)
        return (game->tile_texture_lava);
    if (avg < -2.0f || avg > 1.0f)
        return (game->tile_texture_rock);
    if (avg < 0.0f)
        return (game->tile_texture_dirt);
    return (game->tile_texture_grass);
}

static void set_vertex_data(sfVertex vertex[4], sfVector2f **map_2d,
    int i, int j)
{
    vertex[0].position = map_2d[i][j];
    vertex[1].position = map_2d[i + 1][j];
    vertex[2].position = map_2d[i + 1][j + 1];
    vertex[3].position = map_2d[i][j + 1];
    vertex[0].texCoords = (sfVector2f){0, 0};
    vertex[1].texCoords = (sfVector2f){64, 0};
    vertex[2].texCoords = (sfVector2f){64, 64};
    vertex[3].texCoords = (sfVector2f){0, 64};
    for (int k = 0; k < 4; k++)
        vertex[k].color = sfWhite;
}

static void draw_face(draw_face_t *ctx, int i, int j)
{
    sfVertex vertex[4];
    sfRenderStates states = {0};

    states.blendMode = sfBlendAlpha;
    states.transform = sfTransform_Identity;
    states.texture = get_tile_texture(ctx->game, ctx->d_map, i, j);
    set_vertex_data(vertex, ctx->map_2d, i, j);
    sfRenderWindow_drawPrimitives(ctx->window, vertex, 4, sfQuads, &states);
}

int draw_2d_map(sfRenderWindow *window, sfVector2f **map_2d,
    int d_map[MAX_X][MAX_Y], game_t *game)
{
    draw_face_t ctx = {window, map_2d, game, d_map};

    for (int i = 0; i < MAX_X - 1; i++)
        for (int j = 0; j < MAX_Y - 1; j++)
            draw_face(&ctx, i, j);
    for (int i = 0; i < MAX_X; i++)
        for (int j = 0; j < MAX_Y; j++)
            draw_cell(window, map_2d, i, j);
    return 0;
}

sfVector2f **create_2d_map(int d_map[MAX_X][MAX_Y], game_t *game)
{
    sfVector2f **map_2d = malloc(sizeof(sfVector2f *) * MAX_X);

    for (int i = 0; i < MAX_X; i++) {
        map_2d[i] = malloc(sizeof(sfVector2f) * MAX_Y);
        for (int j = 0; j < MAX_Y; j++) {
            map_2d[i][j] = project_iso(i, j, d_map[i][j], game);
        }
    }
    return map_2d;
}
