/*
** EPITECH PROJECT, 2025
** csfml.h
** File description:
** Functions for csfml.
*/

#include <SFML/Audio.h>
#include <SFML/Graphics.h>
#include <SFML/System.h>
#include <stdbool.h>

#ifndef CSFML_H
    #define CSFML_H

typedef struct diff_t{
    sfFloatRect bounds[4];
    sfTexture *texture[4];
    sfSprite *sprite[4];
    bool visible;
} diff_t;

typedef struct music_t{
    sfMusic *music1;
    sfMusic *music2;
    sfMusic *music3;
} music_t;

typedef struct drone_t{
    sfSprite *sprite;
    sfTexture *texture[3];
    sfVector2f pos;
    sfClock *clock;
    sfClock *animation;
    sfFloatRect hit;
    sfClock *death_timer;
    bool dying;
    float anim;
    int frame;
} drone_t;

typedef struct movement_t{
    float speed;
    float scaleX;
    float scaleY;
    float dt;
    int randomY;
} movement_t;

typedef struct sfml_t{
    sfVideoMode mode;
    sfRenderWindow *window;
    sfTexture *texture;
    sfTexture *texture2;
    sfSprite *sprite;
    sfSprite *sprite2;
    sfFont *font;
    sfText *text;
    sfMusic *music;
    sfEvent event;
    sfVector2u textureSize;
    sfVector2i mouse;
    sfFloatRect bounds;
    sfVector2f pos;
    sfClock *clock;
    sfTime dtTime;
    drone_t *drones[10];
    sfTexture *dr_texture[3];
    sfClock *spawn_clock;
    sfFont *font_score;
    sfText *score_text;
    sfTexture *score_texture;
    sfSprite *score_sprite;
    int difficulty;
    float drone_speed;
    bool choose_diff;
    bool visible;
    int count;
    int health;
    int score;
} sfml_t;

int window(void);
int run_window(drone_t *drone, music_t *ost, sfml_t *button_play, sfml_t *sf);
int destroy(sfml_t *sf);
int drone_offscreen(drone_t *drone, sfml_t *sf, int i);
int files(drone_t *drone, music_t *sounds, sfml_t *button_play, sfml_t *sf);
int music_manager(music_t *sounds, bool visible);
int setup(drone_t *drone, music_t *sounds, sfml_t *button_play, sfml_t *sf);
int destroy_drone(sfml_t *sf, int i);
int fly(sfml_t *sf, drone_t *drone, int i, movement_t *move);
void update_score(sfml_t *sf);
void difficulty(sfml_t *sf, diff_t *diff);
void difficulty_files(diff_t *diff);
void difficulty_menu(sfml_t *sf, diff_t *diff);
void diff_menu_select(sfml_t *sf, diff_t *diff);
int run_window2(sfml_t *sf, music_t *sounds);
int spawn_drones(sfml_t *sf);
int move_drones(sfml_t *sf);
int buttons(sfml_t *sf, sfml_t *button_play, drone_t *drone);
int run_window(drone_t *drone, music_t *ost, sfml_t *button_play, sfml_t *sf);
void setup_2(sfml_t *sf, sfml_t *button_play);

#endif
