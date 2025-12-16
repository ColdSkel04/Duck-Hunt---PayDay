/*
** EPITECH PROJECT, 2025
** more_functions.c
** File description:
** functions for yk
*/

#include "my.h"
#include "csfml.h"

int run_window2(sfml_t *sf, music_t *sounds)
{
    sfRenderWindow_drawSprite(sf->window, sf->score_sprite, NULL);
    sfRenderWindow_drawText(sf->window, sf->score_text, NULL);
    music_manager(sounds, sf->visible);
    sfRenderWindow_display(sf->window);
    return 0;
}

void setup_2(sfml_t *sf, sfml_t *button_play)
{
    for (int i = 0; i < 10; i++)
        sf->drones[i] = NULL;
    sf->visible = true;
    button_play->sprite = sfSprite_create();
    sfSprite_setScale(sf->sprite, sf->pos);
    sfSprite_setTexture(sf->sprite, sf->texture, sfTrue);
    button_play->sprite2 = sfSprite_create();
    sfSprite_setTexture(button_play->sprite, button_play->texture, sfTrue);
    sfSprite_setPosition(button_play->sprite, (sfVector2f){450, 100});
    sfSprite_setTexture(button_play->sprite2, button_play->texture2, sfTrue);
    sfSprite_setPosition(button_play->sprite2, (sfVector2f){450, 300});
    sf->visible = true;
    sfSprite_setScale(button_play->sprite, (sfVector2f){1, 1});
    sfSprite_setScale(button_play->sprite2, (sfVector2f){1, 1});
}

int destroy_drones2(drone_t *drone, sfml_t *sf, int last, int i)
{
    if (drone->dying &&
        sfTime_asSeconds(sfClock_getElapsedTime(drone->death_timer)) >= 0.3f){
        last = sf->count - 1;
        sfSprite_destroy(drone->sprite);
        sfClock_destroy(drone->clock);
        sfClock_destroy(drone->animation);
        sfClock_destroy(drone->death_timer);
        free(drone);
        sf->drones[i] = sf->drones[last];
        sf->drones[last] = NULL;
        sf->count -= 1;
        sf->score += 1;
        update_score(sf);
        return -1;
    }
    return 0;
}
