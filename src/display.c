#include <stdio.h>
#include "GLCD.h"
#include "media.h"
#include "pictures.h"

static const char *const choices[] = {"Photo gallery","MP3 player","Snake","Stopwatch"};
static void text_line(unsigned int line, unsigned int column, unsigned int font,
                      const char *text, unsigned short ink, unsigned short paper) {
    GLCD_SetTextColor(ink);
    GLCD_SetBackColor(paper);
    GLCD_DisplayString(line, column, font, (unsigned char *)text);
}
static void rectangle(unsigned int x, unsigned int y, unsigned int w,
                      unsigned int h, unsigned short colour) {
    GLCD_SetTextColor(colour);
    GLCD_Bargraph(x, y, w, h, 1024);
}
static void title(const char *name) {
    rectangle(0, 0, 320, 25, Navy);
    text_line(0, 1, 1, name, White, Navy);
}

static void gallery(void) {
    unsigned int x, y, repeat;
    unsigned short row[PIC_WIDTH * 4];
    char label[38];
    /* One enlarged row in RAM. A one-row bitmap has no vertical flip. */
    for (y = 0; y < PIC_HEIGHT; ++y) {
        for (x = 0; x < PIC_WIDTH * 4; ++x) row[x] = pictures[photo][y][x / 4];
        for (repeat = 0; repeat < 4; ++repeat)
            GLCD_Bitmap((320 - PIC_WIDTH * 4) / 2, 45 + y * 4 + repeat,
                        PIC_WIDTH * 4, 1, (unsigned char *)row);
    }
    sprintf(label, "%u/%u  %s", photo + 1, PHOTOS, picture_names[photo]);
    text_line(23, 3, 0, label, White, Navy);
    text_line(27, 3, 0, "LEFT/RIGHT: browse   PRESS: menu", Yellow, Navy);
}
static void cell(unsigned int x, unsigned int y, unsigned short colour) {
    rectangle(16 + 18*x, 29 + 18*y, 17, 17, colour);
}
void media_draw(void) {
    static int old_screen = -1;
    static unsigned int old_x[CELLS], old_y[CELLS], old_length;
    unsigned int i;
    char line[32];
    int changed = (old_screen != (int)screen);
    if (changed) {
        GLCD_Clear(Navy);
        old_screen = screen;
        old_length = 0;
    }
    switch (screen) {
    case MENU:
        title("Media center");
        for (i = 0; i < 4; ++i) {
            unsigned short paper = i == choice ? DarkCyan : Navy;
            rectangle(12, (2 + i)*24, 296, 24, paper);
            text_line(2+i, 1, 1, choices[i], White, paper);
        }
        text_line(26, 3, 0, "UP/DOWN: choose   PRESS: open", Yellow, Navy);
        break;
    case GALLERY:
        title("Photo gallery");
        rectangle(0,184,320,8,Navy);
        gallery();
        break;
    case AUDIO:
        title("MP3 player");
        text_line(4, 3, 0, "USB speaker", White, Navy);
        rectangle(0, 64, 320, 48, Navy);
        if (audio_error()) {
            sprintf(line, "USB setup error %u", audio_error());
            text_line(9, 3, 0, line, Yellow, Navy);
            text_line(12, 3, 0, "Exit, check USB cable, then retry.", White, Navy);
        } else text_line(9, 3, 0, "Track: Nyan Cat (play on PC)", White, Navy);
        text_line(14, 3, 0, "Open pc_media/Nyan_Cat.mp3 on the PC.", White, Navy);
        text_line(17, 3, 0, "Volume: turn the board potentiometer.", White, Navy);
        text_line(26, 3, 0, "PRESS or LEFT: disconnect and return", Yellow, Navy);
        break;
    case SNAKE:
        if (changed || length < old_length || round_state != PLAYING)
            GLCD_Clear(Navy);
        /* Only snake cells need repainting between steps. */
        for (i = 0; i < old_length; ++i) cell(old_x[i],old_y[i],Black);
        if (changed || (length == 3 && old_length == 0))
            rectangle(16,29,COLS*18,ROWS*18,Black);
        if (round_state == PLAYING) {
            sprintf(line,"Snake %u  Best %u",length-3,best);title(line);
            cell(food_x,food_y,Yellow);
            for (i = 0; i < length; ++i) {
                cell(snake_x[i],snake_y[i],i == 0 ? Cyan : Green);
                old_x[i] = snake_x[i]; old_y[i] = snake_y[i];
            }
            old_length = length;
            text_line(27,3,0,"STEER: joystick   PRESS: menu",White,Navy);
        } else {
            GLCD_Clear(Navy);
            title(round_state == WON ? "Board cleared!" : "Game over");
            sprintf(line,"Score: %u",length-3);
            text_line(3,2,1,line,White,Navy);
            sprintf(line,"Best: %u",best);
            text_line(4,2,1,line,White,Navy);
            text_line(25,3,0,"UP: play again   PRESS: menu",Yellow,Navy);
            old_length = 0;
        }
        break;
    case WATCH:
        title("Stopwatch");
        sprintf(line,"%02lu:%02lu",(unsigned long)(elapsed_ms/60000),
                (unsigned long)(elapsed_ms/1000 % 60));
        rectangle(0,72,320,24,Navy);
        text_line(3,3,1,line,White,Navy);
        text_line(16,4,0,running ? "Running" : "Stopped",Cyan,Navy);
        text_line(23,4,0,"UP: start/pause   DOWN: reset",White,Navy);
        text_line(26,4,0,"PRESS: menu",Yellow,Navy);
        break;
    }
}
