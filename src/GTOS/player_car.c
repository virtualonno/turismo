#include "texture_sprite.h"
#include "gtos_internal.h"

void draw_sprite_scaled(TextureSprite *a0, char *a1, int a2, int a3, unsigned char a4_in, int a5);

void draw_player_car(int ot, int x, int y, int player, int colour, int angle, int z, int flags)
{
    int tpage;
    char *model;
    int clut;

    if (g_gtos_car_preview_ready[player] == 0) {
        draw_sprite_scaled(&g_gtos_car_spinner_sprite, (char *)ot, x - ((unsigned int)g_gtos_car_spinner_sprite.w >> 1), y, 0x80, 0x80);
    } else {
        if (g_gtos_car_preview_stage[player] == 8) {
            /* explicit player != 0 guard preserves GCC 2.7.2 branch sequence */
            if (player != 0 && player == 1) {
                model = g_gtos_p2_car_model_buf;
                tpage = 0x17;
                clut = (colour << 8) + 0x4000 | 0x20;
            } else {
                model = g_gtos_p1_car_model_buf;
                tpage = 0x15;
                clut = (colour << 8) + 0x4000 | 0x18;
            }
            car_display_render(ot, x, y, angle, model, tpage, clut, 0x1d, 0x7c38, z, flags);
        }
    }
}
