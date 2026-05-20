/*
** EPITECH PROJECT, 2026
** map data
** File description:
** global map initializer
*/

#include "../include/my.h"

void init_map(int grid[MAX_Y][MAX_X])
{
    for (int y = 0; y < MAX_Y; y++)
        for (int x = 0; x < MAX_X; x++)
            grid[y][x] = 0;
}
