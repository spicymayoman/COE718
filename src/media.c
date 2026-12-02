#include "media.h"

enum Screen screen = MENU;
enum Round round_state;
unsigned int choice, photo, length, best;
unsigned char snake_x[CELLS], snake_y[CELLS], food_x, food_y;
int running;
uint32_t elapsed_ms;
static int dx, dy, next_dx, next_dy;
static uint32_t last_step, last_watch;
static unsigned int food_cursor;

/* Walk the whole grid if needed. The bounded search also works near a win. */
static void place_food(void) {
    unsigned int check, i, x, y;
    for (check = 0; check < CELLS; ++check) {
        food_cursor = (food_cursor + 37) % CELLS;
        x = food_cursor % COLS;
        y = food_cursor / COLS;
        for (i = 0; i < length; ++i)
            if (snake_x[i] == x && snake_y[i] == y) break;
        if (i == length) {
            food_x = x; food_y = y;
            return;
        }
    }
}

static void new_round(uint32_t now) {
    unsigned int i;
    length = 3;
    for (i = 0; i < length; ++i) {
        snake_x[i] = (unsigned char)(5 - i);
        snake_y[i] = 5;
    }
    dx = next_dx = 1; dy = next_dy = 0;
    last_step = now;
    round_state = PLAYING;
    food_cursor = now % CELLS;
    place_food();
}

static void move_snake(void) {
    int x, y, eating;
    unsigned int i, occupied;
    dx = next_dx; dy = next_dy;
    x = snake_x[0] + dx; y = snake_y[0] + dy;
    if (x < 0 || x >= COLS || y < 0 || y >= ROWS) {
        round_state = LOST; return;
    }
    eating = (x == food_x && y == food_y);
    /* The old tail vacates its cell on a normal step. */
    occupied = eating ? length : length - 1;
    for (i = 0; i < occupied; ++i) {
        if (snake_x[i] == x && snake_y[i] == y) {
            round_state = LOST; return;
        }
    }
    if (eating) ++length;
    for (i = length - 1; i > 0; --i) {
        snake_x[i] = snake_x[i-1]; snake_y[i] = snake_y[i-1];
    }
    snake_x[0] = (unsigned char)x; snake_y[0] = (unsigned char)y;
    if (eating) {
        if (length - 3 > best) best = length - 3;
        if (length == CELLS) round_state = WON;
        else place_food();
    }
}

static void update_watch(uint32_t now) {
    /* Unsigned subtraction also handles wrap of the millisecond tick. */
    if (running) elapsed_ms += now - last_watch;
    last_watch = now;
}

static unsigned int audio_fault;

void media_key(unsigned int key, uint32_t now) {
    switch (screen) {
    case MENU:
        if (key == KBD_UP) choice = (choice + 3) % 4;
        else if (key == KBD_DOWN) choice = (choice + 1) % 4;
        else if (key == KBD_SELECT) {
            screen = (enum Screen)(choice + 1);
            if (screen == GALLERY) photo = 0;
            if (screen == AUDIO) {
                audio_fault = 0;
                media_draw(); /* Show exit instructions before USB setup. */
                audio_start();
            }
            if (screen == SNAKE) new_round(now);
            if (screen == WATCH) { running = 0; elapsed_ms = 0; last_watch = now; }
        } else return;
        break;
    case GALLERY:
        if (key == KBD_LEFT) photo = (photo + PHOTOS - 1) % PHOTOS;
        else if (key == KBD_RIGHT) photo = (photo + 1) % PHOTOS;
        else if (key == KBD_SELECT) screen = MENU;
        else return;
        break;
    case AUDIO:
        if (!(key & (KBD_SELECT | KBD_LEFT))) return;
        audio_stop();
        screen = MENU;
        break;
    case SNAKE:
        if (key == KBD_SELECT) screen = MENU;
        else if (round_state != PLAYING && key == KBD_UP) new_round(now);
        else {
            if (round_state != PLAYING) return;
            /* Check against the last physical move, even after rapid key presses. */
            if (key == KBD_UP && !dy) { next_dx = 0; next_dy = -1; }
            if (key == KBD_DOWN && !dy) { next_dx = 0; next_dy = 1; }
            if (key == KBD_LEFT && !dx) { next_dx = -1; next_dy = 0; }
            if (key == KBD_RIGHT && !dx) { next_dx = 1; next_dy = 0; }
            return;
        }
        break;
    case WATCH:
        update_watch(now);
        if (key == KBD_UP) running = !running;
        else if (key == KBD_DOWN) { elapsed_ms = 0; running = 0; }
        else if (key == KBD_SELECT) { elapsed_ms = 0; running = 0; screen = MENU; }
        else return;
        break;
    }
    media_draw();
}

void media_tick(uint32_t now) {
    uint32_t old_seconds;
    if (screen == AUDIO && audio_error() && !audio_fault) {
        audio_stop();
        audio_fault = 1;
        media_draw();
    }
    if (screen == WATCH && running) {
        old_seconds = elapsed_ms / 1000;
        update_watch(now);
        if (old_seconds != elapsed_ms / 1000) media_draw();
    }
    if (screen == SNAKE && round_state == PLAYING && now - last_step >= 250) {
        last_step = now;
        move_snake();
        media_draw();
    }
}
