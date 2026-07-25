#include "tft_drive.h"
#include "gp_drive.h"
#include "systick.h"
#include "SPI_drive.h"
#define LCD_WIDTH 240
#define LCD_HEIGHT 320
unsigned char screen_buffer_tft[35][480];

uint16_t C_SKIN;
uint16_t C_WHITE;
uint16_t C_BLACK;
uint16_t C_BG;

void draw_rect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color)
{
    if(x >= LCD_WIDTH || y >= LCD_HEIGHT) return;
    if(x + w > LCD_WIDTH)  w = LCD_WIDTH  - x;
    if(y + h > LCD_HEIGHT) h = LCD_HEIGHT - y;
    if(w == 0 || h == 0) return;

    set_box(1, x, y, x + w - 1, y + h - 1);
    uint32_t pixels = (uint32_t)w * h;
    while(pixels--) ILI9341_DrawColor(color);
}


void draw_eye(uint16_t x, uint16_t y, uint8_t open, int8_t look_x)
{
    if(!open)
    {
        draw_rect(x, y, 50, 50, C_SKIN);
        draw_rect(x + 6, y + 23, 38, 4, C_BLACK);
        return;
    }

    draw_rect(x, y, 50, 50, C_WHITE);

    int16_t px = x + 16 + look_x;
    int16_t py = y + 16;
    if(px < x + 4) px = x + 4;
    if(px > x + 28) px = x + 28;
    draw_rect(px, py, 18, 18, C_BLACK);
}

void mouth_happy(uint16_t c) {
    draw_rect(95, 205, 50, 5, c);
    draw_rect(85, 210, 70, 5, c);
    draw_rect(75, 215, 90, 5, c);
    draw_rect(85, 220, 70, 5, c);
    draw_rect(95, 225, 50, 5, c);   // U-smile
}

void mouth_sad(uint16_t c) {
    draw_rect(75, 205, 90, 5, c);
    draw_rect(85, 210, 70, 5, c);
    draw_rect(95, 215, 50, 5, c);
    draw_rect(105, 220, 30, 5, c);  // inverted U (frown)
}

void mouth_angry(uint16_t c) {
    draw_rect(80, 212, 80, 6, c);
    draw_rect(70, 218, 20, 5, c);   // gritted left corner
    draw_rect(150, 218, 20, 5, c);  // gritted right corner
}

void mouth_surprised(uint16_t c) {
    draw_rect(105, 195, 30, 8, c);
    draw_rect(100, 203, 40, 8, c);
    draw_rect(100, 211, 40, 8, c);
    draw_rect(105, 219, 30, 8, c);  // blocky "O"
}

void mouth_neutral(uint16_t c) {
    draw_rect(85, 212, 70, 6, c);
}

void eb_happy_l(uint16_t c) { draw_rect(55,  85, 50, 6, c); }
void eb_happy_r(uint16_t c) { draw_rect(135, 85, 50, 6, c); }

void eb_sad_l(uint16_t c) {
    draw_rect(55,  80, 25, 6, c);
    draw_rect(80,  86, 25, 6, c);
}
void eb_sad_r(uint16_t c) {
    draw_rect(135, 86, 25, 6, c);
    draw_rect(160, 80, 25, 6, c);
}

void eb_angry_l(uint16_t c) {
    draw_rect(55,  88, 20, 6, c);
    draw_rect(75,  95, 30, 6, c);
}
void eb_angry_r(uint16_t c) {
    draw_rect(165, 88, 20, 6, c);
    draw_rect(135, 95, 30, 6, c);
}

void eb_surprised_l(uint16_t c) { draw_rect(60,  72, 40, 6, c); }
void eb_surprised_r(uint16_t c) { draw_rect(140, 72, 40, 6, c); }

void eb_neutral_l(uint16_t c) { draw_rect(55,  92, 50, 6, c); }
void eb_neutral_r(uint16_t c) { draw_rect(135, 92, 50, 6, c); }



void face_happy(void) {
    ILI9341_FillScreen(C_SKIN);
    ILI9341_WriteStr_Optimized(95, 20, "HAPPY", C_BLACK, C_SKIN);
    eb_happy_l(C_BLACK); eb_happy_r(C_BLACK);
    draw_eye(55,  110, 1, 0);
    draw_eye(135, 110, 1, 0);
    mouth_happy(C_BLACK);
}

void face_sad(void) {
    ILI9341_FillScreen(C_SKIN);
    ILI9341_WriteStr_Optimized(100, 20, "SAD", C_BLACK, C_SKIN);
    eb_sad_l(C_BLACK); eb_sad_r(C_BLACK);
    draw_eye(55,  110, 1, 0);
    draw_eye(135, 110, 1, 0);
    mouth_sad(C_BLACK);
}

void face_angry(void) {
    ILI9341_FillScreen(C_SKIN);
    ILI9341_WriteStr_Optimized(90, 20, "ANGRY", C_BLACK, C_SKIN);
    eb_angry_l(C_BLACK); eb_angry_r(C_BLACK);
    draw_eye(55,  110, 1, 0);
    draw_eye(135, 110, 1, 0);
    mouth_angry(C_BLACK);
}

void face_surprised(void) {
    ILI9341_FillScreen(C_SKIN);
    ILI9341_WriteStr_Optimized(75, 20, "SHOCKED", C_BLACK, C_SKIN);
    eb_surprised_l(C_BLACK); eb_surprised_r(C_BLACK);
    draw_eye(55,  110, 1, 0);
    draw_eye(135, 110, 1, 0);
    mouth_surprised(C_BLACK);
}

void face_neutral(void) {
    ILI9341_FillScreen(C_SKIN);
    ILI9341_WriteStr_Optimized(85, 20, "NEUTRAL", C_BLACK, C_SKIN);
    eb_neutral_l(C_BLACK); eb_neutral_r(C_BLACK);
    draw_eye(55,  110, 1, 0);
    draw_eye(135, 110, 1, 0);
    mouth_neutral(C_BLACK);
}


void anim_blink(void)
{
    draw_eye(55,  110, 0, 0);
    draw_eye(135, 110, 0, 0);
    DelayMs(120);

    draw_eye(55,  110, 1, 0);
    draw_eye(135, 110, 1, 0);
    DelayMs(120);
}

void anim_look_around(void)
{
    int8_t dirs[5] = {-6, -3, 0, 3, 6};
    for(uint8_t i = 0; i < 5; i++)
    {
        draw_eye(55,  110, 1, dirs[i]);
        draw_eye(135, 110, 1, dirs[i]);
        DelayMs(180);
    }
}

void man(void)
{
	draw_rect(0,0,20,40,set_color(0,0,0));
}



int main(void)
{
    ILI9341_Init();          

    // Pre-compute colors
    C_SKIN  = set_color(255, 220, 150);
    C_WHITE = set_color(255, 255, 255);
    C_BLACK = set_color(0, 0, 0);
    C_BG    = set_color(60, 60, 80);
 

  while(1)
    {
        // 1. HAPPY
        face_happy();
        DelayMs(800);
        anim_blink();
        DelayMs(600);

        // 2. SURPRISED
        face_surprised();
        DelayMs(800);
        anim_blink();
        anim_look_around();
        DelayMs(400);

        // 3. ANGRY
        face_angry();
        DelayMs(800);
        anim_blink();
        DelayMs(600);

        // 4. SAD
        face_sad();
        DelayMs(800);
        anim_blink();
        DelayMs(600);

        // 5. NEUTRAL
        face_neutral();
        DelayMs(800);
        anim_blink();
        anim_look_around();
        DelayMs(400);
    }
		

	
}