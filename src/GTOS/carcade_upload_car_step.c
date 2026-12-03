#include "carcade.h"

extern signed char k_gtos_arcade_car_slot_map[][4];
extern struct CarcadeSlot g_gtos_carcade_slots[][4];
extern signed char g_gtos_car_preview_ready[];
extern signed char g_gtos_car_preview_stage[];
extern unsigned char g_gtos_ui_blink_phase;
extern struct CarcadeTexHdr g_gtos_p1_car_tex_buf;
extern struct CarcadeTexHdr g_gtos_p2_car_tex_buf;
extern struct CarcadeTexHdr g_gtos_p1_car_model_buf;
extern struct CarcadeTexHdr g_gtos_p2_car_model_buf;
void lz77_decompress(void *, int, int);
void load_texture_page();
void load_car_clut(void *, int, int);
void car_model_relocate(void *, int);

void carcade_upload_car_step(int maker, int car_slot, int player)
{
    int idx = k_gtos_arcade_car_slot_map[maker][car_slot];
    struct CarcadeTexHdr *buf;
    int tp, cx, cy, n, i;

    if (g_gtos_carcade_slots[player][idx].f16 == 0) {
        g_gtos_car_preview_ready[player] = 0;
        return;
    }
    switch (g_gtos_car_preview_stage[player]) {
    case 0:
        g_gtos_car_preview_stage[player] = 1;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    {
        signed char *p = &g_gtos_car_preview_stage[player];
        (*p)++;
        break;
    }
    case 5:
    {
        struct CarcadeSlot *sl;
        if (player == 0) {
            if (g_gtos_ui_blink_phase & 1) {
                break;
            }
            buf = &g_gtos_p1_car_tex_buf;
        } else {
            if ((g_gtos_ui_blink_phase & 1) == 0) {
                break;
            }
            buf = &g_gtos_p2_car_tex_buf;
        }
        sl = (struct CarcadeSlot *)((char *)g_gtos_carcade_slots + (idx * 20 + player * 80));
        lz77_decompress(buf, sl->f0, sl->f4);
        g_gtos_car_preview_stage[player] = 6;
        break;
    }
    case 6:
        if (player == 0) {
            if (g_gtos_ui_blink_phase & 1) {
                break;
            }
            buf = &g_gtos_p1_car_tex_buf;
            tp = 21;
            cx = 384;
        } else {
            if ((g_gtos_ui_blink_phase & 1) == 0) {
                break;
            }
            buf = &g_gtos_p2_car_tex_buf;
            tp = 23;
            cx = 512;
        }
        cy = 256;
        load_texture_page(buf, tp);
        n = buf->count;
        for (i = 0; i < n; i++) {
            load_car_clut(buf, (cx >> 4) | (cy << 6), i);
            cy += 4;
        }
        g_gtos_car_preview_stage[player] = 7;
        break;
    case 7:
    {
        struct CarcadeSlot *sl;
        if (player == 0) {
            if (g_gtos_ui_blink_phase & 1) {
                break;
            }
            buf = &g_gtos_p1_car_model_buf;
            tp = 21;
        } else {
            if ((g_gtos_ui_blink_phase & 1) == 0) {
                break;
            }
            buf = &g_gtos_p2_car_model_buf;
            tp = 23;
        }
        sl = (struct CarcadeSlot *)((char *)g_gtos_carcade_slots + (idx * 20 + player * 80));
        lz77_decompress(buf, sl->f8, sl->f12);
        g_gtos_car_preview_stage[player] = 8;
        car_model_relocate(buf, tp);
        break;
    }
    }
    g_gtos_car_preview_ready[player] = 1;
}
