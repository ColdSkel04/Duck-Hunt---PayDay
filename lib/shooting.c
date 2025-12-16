/*
** EPITECH PROJECT, 2025
** shooting.c
** File description:
** Functions of enemy and player
*/

#include "my.h"
#include "csfml.h"

int destroy_drone(sfml_t *sf, int i)
{
    int last = 0;
    drone_t *drone = sf->drones[i];

    if (!drone)
        return 0;
    sf->mouse = sfMouse_getPositionRenderWindow(sf->window);
    drone->hit = sfSprite_getGlobalBounds(drone->sprite);
    if (sfFloatRect_contains(&drone->hit, sf->mouse.x, sf->mouse.y) &&
        sf->event.type == sfEvtMouseButtonPressed && !drone->dying){
        drone->dying = true;
        sfClock_restart(drone->death_timer);
        sfSprite_setTexture(drone->sprite, drone->texture[2], sfTrue);
        return 0;
    }
    return 0;
}

int fly(sfml_t *sf, drone_t *drone, int i, movement_t *move)
{
    if (!drone || drone->dying)
        return 0;
    move->dt = sfTime_asSeconds(sfClock_restart(drone->clock));
    drone->pos.x += move->speed * move->dt;
    sfSprite_setPosition(drone->sprite, drone->pos);
    drone->anim = sfTime_asSeconds(sfClock_getElapsedTime(drone->animation));
    if (drone->anim >= 1.0f) {
        drone->frame = (drone->frame + 1) % 2;
        sfSprite_setTexture(drone->sprite, drone->texture[drone->frame],
            sfTrue);
        sfClock_restart(drone->animation);
    }
    return 0;
}

void update_score(sfml_t *sf)
{
    char buffer[32];

    sprintf(buffer, "Score: %d", sf->score);
    sfText_setString(sf->score_text, buffer);
}

void difficulty_files(diff_t *diff)
{
    const char *paths[4] = {
        "assets/normal.png",
        "assets/hard.png",
        "assets/veryhard.png",
        "assets/insane.png"
    };

    for (int i = 0; i < 4; i++) {
        diff->texture[i] = sfTexture_createFromFile(paths[i], NULL);
        diff->sprite[i] = sfSprite_create();
        sfSprite_setTexture(diff->sprite[i], diff->texture[i], sfTrue);
        sfSprite_setPosition(diff->sprite[i], (sfVector2f){450, 100 + 150 * i});
    }
    diff->visible = true;
}
