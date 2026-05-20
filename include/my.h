/*
** EPITECH PROJECT, 2026
** my.h
** File description:
** my.h for my_world
*/

#ifndef MYLIB
    #define MYLIB
    #define ERROR 84
    #define MAX_Y 10
    #define MAX_X 10
    #define PY 3.14159
    #include <math.h>
    #include <stdlib.h>
    #include <stdio.h>
    #include <time.h>
    #include <unistd.h>
    #include <SFML/Audio.h>
    #include <SFML/System.h>
    #include <SFML/Graphics.h>
    #include <SFML/Window.h>

typedef enum game_state_e {
    MENU,
    PLAYING,
    PAUSED
} game_state_t;

typedef struct button_s {
    sfSprite *sprite;
    sfTexture *tex_idle;
    sfTexture *tex_hover;
    sfTexture *tex_click;
    sfRectangleShape *shape;
} button_t;

typedef enum edit_mode_e {
    NONE,
    SELECT,
    RAISE,
    LOWER,
    RESET
} edit_mode_t;

typedef struct game_s {
    sfTexture *tile_texture_grass;
    sfTexture *tile_texture_dirt;
    sfTexture *tile_texture_rock;
    sfTexture *tile_texture_lava;
    sfTexture *tile_texture;
    sfRenderWindow *window;
    sfTexture *texture;
    sfSprite *sprite;
    sfClock *clock;
    sfIntRect area;
    sfTexture *background_texture;
    sfRectangleShape *toolbar;
    sfVector2f toolbar_size;
    sfVector2f toolbar_position;
    sfSprite *background_sprite;
    sfMusic *music;
    float delta_time;
    int cam_x;
    int cam_y;
    float zoom;
    int mouse_x;
    int mouse_y;
    int left_click;
    int right_click;
    float rotation;
    int sel_x;
    int sel_y;
    button_t *btn_select;
    button_t *btn_up;
    button_t *btn_down;
    button_t *btn_reset;
    button_t *btn_reset_all;
    game_state_t state;
    edit_mode_t current_mode;
} game_t;

typedef struct draw_face_s {
    sfRenderWindow *window;
    sfVector2f **map_2d;
    game_t *game;
    int (*d_map)[MAX_X];
} draw_face_t;

typedef struct update_ctx_s {
    game_t *game;
    sfVector2f **map_2d;
    int (*d_map)[MAX_Y];
    int mode;
} update_ctx_t;

typedef struct closest_s {
    sfVector2i mouse;
    float min_dist;
    int sel_x;
    int sel_y;
} closest_t;

sfRectangleShape *create_button_shape(float x, float y,
    float width, float height);
void draw_selected_points(game_t *game, sfVector2f **map_2d);
void handle_events(game_t *game, sfEvent *event,
    sfVector2f **map_2d, int d_map[MAX_X][MAX_Y]);
void modify_map(game_t *game, sfVector2f **map_2d,
    int d_map[MAX_X][MAX_Y], int mode);
void update_button(button_t *button, game_t *game);
int is_button_clicked(sfRectangleShape *shape, sfEvent *event);
sfVector2f project_iso(int x, int y, int z, game_t *game);
int init_game(game_t *game);
sfVector2f **create_2d_map(int d_map[MAX_X][MAX_Y], game_t *game);
void free_map(sfVector2f **map_2d);
void init_map(int grid[MAX_Y][MAX_X]);
sfVertexArray *create_line(sfVector2f *p1,
    sfVector2f *p2, float thickness);
int draw_2d_map(sfRenderWindow *window, sfVector2f **map_2d,
    int d_map[MAX_X][MAX_Y], game_t *game);
int init_window(game_t *game);
void game_loop(game_t *game, int d_map[MAX_X][MAX_Y]);
void display_menu(game_t *game);
void init_map(int grid[MAX_Y][MAX_X]);
void destroy_game(game_t *game);
void select_closest_point(game_t *game, sfVector2f **map_2d);
int init_button_assets_select(button_t *btn);
int init_button_assets_up(button_t *btn);
int init_button_assets_down(button_t *btn);
int init_button_assets_reset(button_t *btn);
int init_button_assets_reset_all(button_t *btn);
void modify_closest_point(game_t *game, sfVector2f **map_2d);
void destroy_game(game_t *game);
#endif
