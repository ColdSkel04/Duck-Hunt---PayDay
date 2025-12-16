/*
** EPITECH PROJECT, 2025
** windows.c
** File description:
** Functions managing windows in csfml.
*/

#include "csfml.h"
#include "my.h"

int files(drone_t *drone, music_t *sounds, sfml_t *button_play, sfml_t *sf)
{
    sf->texture = sfTexture_createFromFile("assets/map.png", NULL);
    sf->dr_texture[0] = sfTexture_createFromFile("assets/drone.png", NULL);
    button_play->texture = sfTexture_createFromFile("assets/play.png", NULL);
    button_play->texture2 = sfTexture_createFromFile("assets/quit.png", NULL);
    sf->dr_texture[1] = sfTexture_createFromFile("assets/drone2.png", NULL);
    sf->dr_texture[2] = sfTexture_createFromFile("assets/explosion.png", NULL);
    sounds->music1 = sfMusic_createFromFile("assets/anticapation.wav");
    sounds->music2 = sfMusic_createFromFile("assets/assault.wav");
    sf->font_score = sfFont_createFromFile("assets/font.otf");
    sf->count = 0;
    sf->mode = (sfVideoMode){1920, 1080, 32};
    sf->window = sfRenderWindow_create((sfVideoMode){1920, 1080, 32},
        "My_hunter", sfResize | sfClose, NULL);
    sf->sprite = sfSprite_create();
    sf->sprite2 = sfSprite_create();
    sf->textureSize = sfTexture_getSize(sf->texture);
    sf->pos.x = 1920.0f / sf->textureSize.x;
    sf->pos.y = 1080.0f / sf->textureSize.y;
    return 0;
}

int setup(drone_t *drone, music_t *sounds, sfml_t *button_play, sfml_t *sf)
{
    setup_2(sf, button_play);
    sf->spawn_clock = sfClock_create();
    sf->health = 100;
    sf->score = 0;
    sf->drone_speed = 300.0f;
    sf->score_text = sfText_create();
    sfText_setFont(sf->score_text, sf->font_score);
    sfText_setCharacterSize(sf->score_text, 40);
    sfText_setColor(sf->score_text, sfWhite);
    sfText_setPosition(sf->score_text, (sfVector2f){40, 40});
    sf->score_sprite = sfSprite_create();
    sfSprite_setPosition(sf->score_sprite, (sfVector2f){20, 10});
    sfSprite_setScale(sf->score_sprite, (sfVector2f){1.0f, 1.0f});
    return 0;
}

int music_manager(music_t *sounds, bool visible)
{
    if (sfMusic_getStatus(sounds->music1) != sfPlaying && visible){
        sfMusic_play(sounds->music1);
    }
    if (sfMusic_getStatus(sounds->music2) != sfPlaying && !visible){
        sfMusic_stop(sounds->music1);
        sfMusic_play(sounds->music2);
    }
    return 0;
}

int destroy(sfml_t *sf)
{
    sfSprite_destroy(sf->sprite);
    sfTexture_destroy(sf->texture);
    sfRenderWindow_destroy(sf->window);
    return 0;
}

int drone_offscreen(drone_t *drone, sfml_t *sf, int i)
{
    int last = 0;

    if (drone->pos.x > 2000){
        last = sf->count - 1;
        sfSprite_destroy(drone->sprite);
        sfClock_destroy(drone->animation);
        sfClock_destroy(drone->clock);
        if (drone->death_timer)
            sfClock_destroy(drone->death_timer);
        free(drone);
        if (i != last)
            sf->drones[i] = sf->drones[last];
        sf->drones[last] = NULL;
        sf->count -= 1;
        return -1;
    }
    return 0;
}
