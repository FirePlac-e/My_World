/*
** EPITECH PROJECT, 2026
** init button
** File description:
** ok
*/
#include "../include/my.h"

int init_button_assets_select(button_t *btn)
{
    btn->tex_idle = sfTexture_createFromFile("asset/select_button1.png", NULL);
    btn->tex_hover = sfTexture_createFromFile("asset/select_button2.jpg",
        NULL);
    btn->tex_click = sfTexture_createFromFile("asset/select_button3.jpg",
        NULL);
    if (!btn->tex_idle || !btn->tex_hover || !btn->tex_click)
        return 84;
    btn->shape = create_button_shape(50, 10, 100, 100);
    if (!btn->shape)
        return 84;
    sfRectangleShape_setTexture(btn->shape, btn->tex_idle, sfTrue);
    return 0;
}

int init_button_assets_up(button_t *btn)
{
    btn->tex_idle = sfTexture_createFromFile("asset/up_button1.jpg", NULL);
    btn->tex_hover = sfTexture_createFromFile("asset/up_button2.jpg", NULL);
    btn->tex_click = sfTexture_createFromFile("asset/up_button3.jpg", NULL);
    if (!btn->tex_idle || !btn->tex_hover || !btn->tex_click)
        return 84;
    btn->shape = create_button_shape(160, 10, 100, 100);
    if (!btn->shape)
        return 84;
    sfRectangleShape_setTexture(btn->shape, btn->tex_idle, sfTrue);
    return 0;
}

int init_button_assets_down(button_t *btn)
{
    btn->tex_idle = sfTexture_createFromFile("asset/down_button1.jpg", NULL);
    btn->tex_hover = sfTexture_createFromFile("asset/down_button2.jpg", NULL);
    btn->tex_click = sfTexture_createFromFile("asset/down_button3.jpg", NULL);
    if (!btn->tex_idle || !btn->tex_hover || !btn->tex_click)
        return 84;
    btn->shape = create_button_shape(270, 10, 100, 100);
    if (!btn->shape)
        return 84;
    sfRectangleShape_setTexture(btn->shape, btn->tex_idle, sfTrue);
    return 0;
}

int init_button_assets_reset(button_t *btn)
{
    (void)btn;
    btn->tex_idle = sfTexture_createFromFile("asset/reset_point_button1.jpg",
        NULL);
    btn->tex_hover = sfTexture_createFromFile("asset/reset_point_button2.jpg",
        NULL);
    btn->tex_click = sfTexture_createFromFile("asset/reset_point_button3.jpg",
        NULL);
    if (!btn->tex_idle || !btn->tex_hover || !btn->tex_click)
        return 84;
    btn->shape = create_button_shape(380, 10, 100, 100);
    if (!btn->shape)
        return 84;
    sfRectangleShape_setTexture(btn->shape, btn->tex_idle, sfTrue);
    return 0;
}

int init_button_assets_reset_all(button_t *btn)
{
    (void)btn;
    btn->tex_idle = sfTexture_createFromFile("asset/reset_button1.jpg", NULL);
    btn->tex_hover = sfTexture_createFromFile("asset/reset_button2.jpg", NULL);
    btn->tex_click = sfTexture_createFromFile("asset/reset_button3.jpg", NULL);
    if (!btn->tex_idle || !btn->tex_hover || !btn->tex_click)
        return 84;
    btn->shape = create_button_shape(490, 10, 100, 100);
    if (!btn->shape)
        return 84;
    sfRectangleShape_setTexture(btn->shape, btn->tex_idle, sfTrue);
    return 0;
}
