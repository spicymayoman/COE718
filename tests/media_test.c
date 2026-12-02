/* Host build: run the actual application and renderer with observable I/O. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "media.h"
#include "GLCD.h"
#include "pictures.h"

static unsigned int starts, stops, lines_drawn;
static uint32_t photo_hash;
static unsigned int usb_error;
unsigned int audio_error(void) { return usb_error; }
static char watch_text[24];

void audio_start(void) { assert(starts == stops); ++starts; }
void audio_stop(void) { if (stops < starts) ++stops; }
void GLCD_Clear(unsigned short c) { (void)c; }
void GLCD_SetTextColor(unsigned short c) { (void)c; }
void GLCD_SetBackColor(unsigned short c) { (void)c; }
void GLCD_Bargraph(unsigned x,unsigned y,unsigned w,unsigned h,unsigned v) {
    assert(x+w <= 320 && y+h <= 240 && v <= 1024);
}
void GLCD_DisplayString(unsigned y,unsigned x,unsigned char font,unsigned char *s) {
    unsigned int w = font ? 16 : 6, h = font ? 24 : 8;
    assert((x + strlen((char *)s))*w <= 320 && (y+1)*h <= 240);
    if (screen==WATCH && y==3 && font) strcpy(watch_text,(char *)s);
}
void GLCD_Bitmap(unsigned x,unsigned y,unsigned w,unsigned h,unsigned char *pixels) {
    unsigned int i;
    const unsigned short *row=(const unsigned short *)pixels;
    assert(x+w<=320 && y+h<=240 && h==1 && w==PIC_WIDTH*4);
    for (i=0;i<w;++i) {
        assert(row[i]==pictures[photo][(y-45)/4][i/4]);
        photo_hash = photo_hash*31u + row[i];
    }
    ++lines_drawn;
}
static void test_menu_gallery_audio(void) {
    uint32_t hashes[PHOTOS];
    unsigned int i;
    media_draw();
    media_key(KBD_UP,0); assert(choice==3);
    media_key(KBD_DOWN,10); assert(choice==0);
    media_key(KBD_SELECT,20); assert(screen==GALLERY);
    media_key(KBD_LEFT,30); assert(photo==PHOTOS-1);
    for (i=0;i<PHOTOS;++i) {
        lines_drawn=0; photo_hash=0;
        media_key(KBD_RIGHT,40+i);
        assert(photo==i && lines_drawn==PIC_HEIGHT*4);
        hashes[i]=photo_hash;
    }
    assert(hashes[0]!=hashes[1] && hashes[1]!=hashes[2] && hashes[0]!=hashes[2]);
    media_key(KBD_SELECT,50); assert(screen==MENU);
    media_key(KBD_DOWN,60);
    for (i=0;i<2;++i) {
        media_key(KBD_SELECT,70); assert(screen==AUDIO && starts==i+1);
        media_key(KBD_RIGHT,80); assert(screen==AUDIO);
        media_key(i ? KBD_LEFT : KBD_SELECT,90); assert(screen==MENU && stops==starts);
    }
    media_key(KBD_SELECT,95); assert(screen==AUDIO);
    usb_error=1;media_tick(96); assert(starts==stops);
    media_key(KBD_SELECT|KBD_UP,97);assert(screen==MENU);
    usb_error=0;
    media_key(KBD_SELECT,98);assert(screen==AUDIO);
    media_key(KBD_LEFT,99);assert(screen==MENU && stops==starts);
    puts("PASS: menu wrap, all three RGB565 images and repeated audio entry/exit");
}
static void test_snake(void) {
    unsigned int i;
    media_key(KBD_DOWN,100); media_key(KBD_SELECT,110);
    assert(screen==SNAKE && length==3);
    food_x=6; food_y=5; media_tick(359); assert(length==3);
    media_tick(360); assert(length==4 && best==1);
    for (i=0;i<length;++i) assert(food_x!=snake_x[i] || food_y!=snake_y[i]);
    media_key(KBD_LEFT,380); media_tick(610); assert(snake_x[0]==7);
    /* Steer into an occupied body cell. */
    snake_x[2]=7; snake_y[2]=4;
    media_key(KBD_UP,630); media_tick(860); assert(round_state==LOST);
    media_key(KBD_UP,900); assert(round_state==PLAYING && length==3 && best==1);
    snake_x[0]=COLS-1; media_tick(1150); assert(round_state==LOST);
    media_key(KBD_UP,1200);
    /* The next cell is the old tail; a non-growing move may enter it. */
    snake_x[2]=6; snake_y[2]=5; food_x=0; food_y=0;
    media_tick(1450); assert(round_state==PLAYING && snake_x[0]==6);
    /* A single free cell remains to the right of the head. */
    length=CELLS-1; snake_x[0]=0; snake_y[0]=0;
    for (i=1;i<length;++i) {snake_x[i]=(i+1)%COLS;snake_y[i]=(i+1)/COLS;}
    food_x=1; food_y=0; media_tick(1700);
    assert(length==CELLS && round_state==WON && best==CELLS-3);
    media_key(KBD_SELECT,1720); assert(screen==MENU);
    puts("PASS: Snake cadence, growth, food placement, reversal, body/wall collisions, restart, tail and win");
}
static void test_watch(void) {
    uint32_t t=0xFFFF8000u;
    media_key(KBD_DOWN,t);media_key(KBD_SELECT,t);assert(screen==WATCH && !running);
    media_key(KBD_UP,t);media_tick(t+60000u);
    assert(elapsed_ms==60000 && !strcmp(watch_text,"01:00"));
    media_key(KBD_UP,t+60125u);media_tick(t+71000u);assert(elapsed_ms==60125);
    media_key(KBD_UP,t+75000u);media_tick(t+76000u);assert(elapsed_ms==61125);
    media_key(KBD_DOWN,t+77000u);assert(!running && elapsed_ms==0);
    media_key(KBD_UP,t+78000u);media_key(KBD_SELECT,t+79000u);
    assert(screen==MENU && !running && elapsed_ms==0);
    media_key(KBD_SELECT,t+80000u);assert(!strcmp(watch_text,"00:00"));
    puts("PASS: stopwatch 60 s, tick rollover, pause, resume, reset, exit and reopen");
}
int main(void) {
    test_menu_gallery_audio();test_snake();test_watch();
    return 0;
}
