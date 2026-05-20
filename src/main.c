/*
** EPITECH PROJECT, 2026
** main.c
** File description:
** main fot my_world
*/
#include "../include/my.h"

void free_map(sfVector2f **map_2d)
{
    for (int i = 0; i < MAX_X; i++)
        free(map_2d[i]);
    free(map_2d);
}

int check_tty(void)
{
    if (!isatty(STDIN_FILENO)) {
        write(STDERR_FILENO,
            "Error: This program must be run in a terminal.\n", 46);
        return 84;
    }
    return 0;
}

int main(void)
{
    game_t game;
    int map[MAX_Y][MAX_X];

    srand(time(NULL));
    init_map(map);
    if (init_game(&game) == 84)
        return 84;
    game.state = MENU;
    display_menu(&game);
    if (game.state == PLAYING)
        game_loop(&game, map);
    destroy_game(&game);
    return 0;
}
