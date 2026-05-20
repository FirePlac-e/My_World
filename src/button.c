/*
** EPITECH PROJECT, 2026
** button
** File description:
** ok
*/
#include "../include/my.h"

sfRectangleShape *create_button_shape(float x, float y,
    float width, float height)
{
    sfRectangleShape *shape = sfRectangleShape_create();
    sfVector2f size = {width, height};
    sfVector2f position = {x, y};

    sfRectangleShape_setSize(shape, size);
    sfRectangleShape_setPosition(shape, position);
    sfRectangleShape_setFillColor(shape, sfWhite);
    return shape;
}

void update_button(button_t *button, game_t *game)
{
    sfVector2i mouse_pose = sfMouse_getPositionRenderWindow(game->window);
    sfFloatRect bounds = sfRectangleShape_getGlobalBounds(button->shape);
    int hovered = sfFloatRect_contains(&bounds, mouse_pose.x, mouse_pose.y);
    int clicked = hovered && sfMouse_isButtonPressed(sfMouseLeft);

    if (clicked)
        sfRectangleShape_setTexture(button->shape, button->tex_click, sfTrue);
    else if (hovered)
        sfRectangleShape_setTexture(button->shape, button->tex_hover, sfTrue);
    else
        sfRectangleShape_setTexture(button->shape, button->tex_idle, sfTrue);
}

int is_button_clicked(sfRectangleShape *shape, sfEvent *event)
{
    sfFloatRect bounds = sfRectangleShape_getGlobalBounds(shape);

    printf("bounds: left=%.1f top=%.1f w=%.1f h=%.1f | click: x=%d y=%d\n",
        bounds.left, bounds.top, bounds.width, bounds.height,
        event->mouseButton.x, event->mouseButton.y);
    if (event->type == sfEvtMouseButtonPressed &&
        event->mouseButton.button == sfMouseLeft)
        return sfFloatRect_contains(&bounds,
            event->mouseButton.x, event->mouseButton.y);
    return 0;
}
