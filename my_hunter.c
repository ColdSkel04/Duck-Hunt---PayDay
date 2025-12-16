/*
** EPITECH PROJECT, 2025
** my_hunter.c
** File description:
** Main file of my_hunter.
*/

#include "lib/my.h"
#include "lib/csfml.h"

int spawn_drones(sfml_t *sf)
{
    drone_t *drone = malloc(sizeof(drone_t));

    if (sf->count >= 10 || !drone)
        return 0;
    for (int i = 0; i < 3; i++)
        drone->texture[i] = sf->dr_texture[i];
    drone->sprite = sfSprite_create();
    drone->animation = sfClock_create();
    drone->clock = sfClock_create();
    drone->dying = false;
    drone->death_timer = sfClock_create();
    drone->pos = (sfVector2f){-100, 200};
    drone->frame = 0;
    drone->anim = 0;
    drone->hit = (sfFloatRect){0, 0, 0, 0};
    sfSprite_setTexture(drone->sprite, drone->texture[0], sfTrue);
    sfSprite_setPosition(drone->sprite, drone->pos);
    sf->drones[sf->count] = drone;
    sf->count++;
    return 0;
}

int move_drones(sfml_t *sf)
{
    movement_t move;
    drone_t *drone;

    move.speed = sf->drone_speed;
    for (int i = 0; i < sf->count; i++){
        drone = sf->drones[i];
        if (!drone)
            continue;
        fly(sf, drone, i, &move);
        sfRenderWindow_drawSprite(sf->window, drone->sprite, NULL);
        if (destroy_drone(sf, i) < 0){
            i--;
            continue;
        }
        if (drone_offscreen(drone, sf, i) < 0) {
            continue;
        }
        i += drone_offscreen(drone, sf, i);
    }
    return 0;
}

int buttons(sfml_t *sf, sfml_t *button_play, drone_t *drone)
{
    if (sf->event.type == sfEvtMouseButtonPressed){
        sf->mouse = sfMouse_getPositionRenderWindow(sf->window);
        sf->bounds = sfSprite_getGlobalBounds(button_play->sprite);
        if (sfFloatRect_contains(&sf->bounds, sf->mouse.x, sf->mouse.y) &&
            sf->visible &&
            sfTime_asSeconds(sfClock_getElapsedTime(sf->spawn_clock)) > 1.0f){
            sf->visible = false;
            spawn_drones(sf);
            sfClock_restart(sf->spawn_clock);
        }
        sf->bounds = sfSprite_getGlobalBounds(button_play->sprite2);
        if (sfFloatRect_contains(&sf->bounds, sf->mouse.x, sf->mouse.y) &&
            sf->visible)
            exit(0);
    }
    return 0;
}

int run_window(drone_t *drone, music_t *ost, sfml_t *button_play, sfml_t *sf)
{
    while (sfRenderWindow_pollEvent(sf->window, &sf->event)){
        if (sf->event.type == sfEvtClosed)
            sfRenderWindow_close(sf->window);
        buttons(sf, button_play, drone);
    }
    if (!sf->visible &&
        sfTime_asSeconds(sfClock_getElapsedTime(sf->spawn_clock)) > 1.0f){
        spawn_drones(sf);
        sfClock_restart(sf->spawn_clock);
    }
    sfRenderWindow_clear(sf->window, sfBlack);
    sfRenderWindow_drawSprite(sf->window, sf->sprite, NULL);
    move_drones(sf);
    if (sf->visible){
        sfRenderWindow_drawSprite(sf->window, button_play->sprite, NULL);
        sfRenderWindow_drawSprite(sf->window, button_play->sprite2, NULL);
    }
    return 0;
}

int main(int ac, char **av)
{
    sfml_t *sf = malloc(sizeof(sfml_t));
    music_t *sounds = malloc(sizeof(music_t));
    sfml_t *button_play = malloc(sizeof(sfml_t));
    drone_t *drone = malloc(sizeof(drone_t));

    if (ac == 2 && av[1][0] == '-' && av[1][1] == 'h'){
        my_putstr("Game inspired of Duck-Hunt and Payday 3.\n");
        my_putstr("Click on play and then on drones to kill them!\n");
        return 0;
    }
    files(drone, sounds, button_play, sf);
    setup(drone, sounds, button_play, sf);
    setup_2(sf, button_play);
    sfRenderWindow_setFramerateLimit(sf->window, 60);
    while (sfRenderWindow_isOpen(sf->window)){
        run_window(drone, sounds, button_play, sf);
        run_window2(sf, sounds);
    }
    return 0;
}
