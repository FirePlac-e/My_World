/*
** EPITECH PROJECT, 2026
** menu
** File description:
** ok
*/
#include "../include/my.h"

static sfRectangleShape *create_start_button(sfTexture **tex_out)
{
    sfRectangleShape *btn = sfRectangleShape_create();
    sfTexture *tex = sfTexture_createFromFile("asset/button_start.jpg", NULL);
    sfVector2f size = {200, 80};
    sfVector2f pos = {572, 400};

    sfRectangleShape_setSize(btn, size);
    sfRectangleShape_setPosition(btn, pos);
    if (tex)
        sfRectangleShape_setTexture(btn, tex, sfTrue);
    else
        sfTexture_createFromFile("asset/button_start.jpg", NULL);
    *tex_out = tex;
    return btn;
}

static int is_start_clicked(sfRectangleShape *btn, sfEvent *event)
{
    sfFloatRect bounds = sfRectangleShape_getGlobalBounds(btn);

    if (event->type == sfEvtMouseButtonPressed &&
        event->mouseButton.button == sfMouseLeft)
        return sfFloatRect_contains(&bounds,
            event->mouseButton.x, event->mouseButton.y);
    return 0;
}

static void handle_menu_loop(game_t *game, sfRectangleShape *start_btn)
{
    sfEvent event;

    while (sfRenderWindow_pollEvent(game->window, &event)) {
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(game->window);
        if (event.type == sfEvtKeyPressed && event.key.code == sfKeySpace)
            game->state = PLAYING;
        if (is_start_clicked(start_btn, &event))
            game->state = PLAYING;
    }
}

static void draw_menu(game_t *game, sfSprite *sprite, sfRectangleShape *btn)
{
    sfRenderWindow_clear(game->window, sfBlack);
    sfRenderWindow_drawSprite(game->window, sprite, NULL);
    sfRenderWindow_drawRectangleShape(game->window, btn, NULL);
    sfRenderWindow_display(game->window);
}

void display_menu(game_t *game)
{
    sfTexture *menu_tex = sfTexture_createFromFile("asset/menu_fond.png", NULL);
    sfTexture *btn_tex = NULL;
    sfSprite *sprite = sfSprite_create();
    sfRectangleShape *btn = create_start_button(&btn_tex);

    sfSprite_setTexture(sprite, menu_tex, sfTrue);
    while (sfRenderWindow_isOpen(game->window) && game->state == MENU) {
        handle_menu_loop(game, btn);
        draw_menu(game, sprite, btn);
    }
    sfRectangleShape_destroy(btn);
    if (btn_tex)
        sfTexture_destroy(btn_tex);
    sfSprite_destroy(sprite);
    sfTexture_destroy(menu_tex);
}
