#ifndef MEDIA_H
#define MEDIA_H
#include <stdint.h>
#include "KBD.h"

#define COLS 16
#define ROWS 10
#define CELLS (COLS * ROWS)
#define PHOTOS 3
enum Screen { MENU, GALLERY, AUDIO, SNAKE, WATCH };
enum Round { PLAYING, LOST, WON };

/* One active screen shares the joystick. Coordinates index fixed-size arrays. */
extern enum Screen screen;
extern unsigned int choice, photo, length, best;
extern unsigned char snake_x[CELLS], snake_y[CELLS], food_x, food_y;
extern enum Round round_state;
extern int running;
extern uint32_t elapsed_ms;
void media_key(unsigned int key, uint32_t now);
void media_tick(uint32_t now);
void media_draw(void);
void audio_start(void);
void audio_stop(void);
unsigned int audio_error(void);
#endif
