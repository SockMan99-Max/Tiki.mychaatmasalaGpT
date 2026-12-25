#include <stdio.h>
#include <string.h>
#include <psp2/ctrl.h>
#include <psp2/display.h>
#include <vita2d.h>

typedef struct { float x, y, stamina; } Player;

int main(void) {
    sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG);
    vita2d_init();
    vita2d_pgf *font = vita2d_load_default_pgf();
    Player player = {270.0f, 430.0f, 100.0f};
    SceCtrlData pad;
    int running = 1;

    while (running) {
        sceCtrlPeekBufferPositive(0, &pad, 1);
        if (pad.buttons & SCE_CTRL_START) running = 0;
        player.x += ((float)pad.lx / 128.0f) * 2.2f;
        player.y += ((float)pad.ly / 128.0f) * 2.2f;
        if (player.x < 24) player.x = 24;
        if (player.x > 520) player.x = 520;
        if (player.y < 170) player.y = 170;
        if (player.y > 500) player.y = 500;

        if ((pad.buttons & SCE_CTRL_CROSS) && player.stamina > 0.0f) {
            player.y -= 1.2f; player.stamina -= 0.12f;
        } else if (player.stamina < 100.0f) player.stamina += 0.04f;
        if (player.stamina < 0) player.stamina = 0;
        if (player.stamina > 100) player.stamina = 100;

        vita2d_start_drawing();
        vita2d_clear_screen();
        vita2d_draw_rectangle(0,0,960,544,RGBA8(17,24,32,255));
        vita2d_draw_rectangle(0,350,960,194,RGBA8(48,55,57,255));
        vita2d_draw_rectangle(120,205,720,145,RGBA8(75,79,76,255));
        vita2d_draw_rectangle(340,105,280,250,RGBA8(91,91,82,255));
        vita2d_draw_rectangle(390,70,180,90,RGBA8(105,103,91,255));
        vita2d_draw_rectangle(250,300,460,12,RGBA8(145,130,103,255));
        vita2d_draw_rectangle(300,235,360,10,RGBA8(145,130,103,255));
        vita2d_draw_rectangle(360,175,240,10,RGBA8(145,130,103,255));
        vita2d_draw_rectangle((int)player.x,(int)player.y,18,30,RGBA8(220,211,180,255));
        if (font) {
            vita2d_pgf_draw_text(font,24,34,RGBA8(245,245,235,255),1.0f,"COLOSSUS: THE FORBIDDEN LAND");
            vita2d_pgf_draw_text(font,24,64,RGBA8(220,220,210,255),0.8f,"Original homebrew prototype");
            vita2d_pgf_draw_text(font,24,510,RGBA8(230,230,220,255),0.8f,"LEFT STICK: MOVE   CROSS: CLIMB   START: QUIT");
            vita2d_pgf_draw_text(font,740,20,RGBA8(245,245,235,255),0.7f,"STAMINA");
        }
        vita2d_draw_rectangle(740,28,190,18,RGBA8(55,55,55,255));
        vita2d_draw_rectangle(740,28,(int)(190.0f*player.stamina/100.0f),18,RGBA8(105,190,130,255));
        vita2d_end_drawing();
        vita2d_swap_buffers();
        sceDisplayWaitVblankStart();
    }
    if (font) vita2d_free_pgf(font);
    vita2d_fini();
    return 0;
}
