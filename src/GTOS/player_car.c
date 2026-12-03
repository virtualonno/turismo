#include "texture_sprite.h"
#include "carcade.h"

#include <sys/types.h>
#include <stdio.h>
#include <libcd.h>

extern TextureSprite g_gtos_car_spinner_sprite;
extern signed char g_gtos_car_preview_ready[];
extern signed char g_gtos_car_preview_stage[];
extern char g_gtos_p1_car_model_buf[];
extern char g_gtos_p2_car_model_buf[];
void car_display_render(int ot, int cx, int cy, int yaw, void *model, int tpage, unsigned short clut, int env_tpage, unsigned short env_clut, int dist, int flags);
void draw_sprite_scaled(TextureSprite *a0, char *a1, int a2, int a3, int a4_in, int a5);

void draw_player_car(int ot, int x, int y, int player, int colour, int angle, int z, int flags)
{
    int tpage;
    void *model;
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

/* Car arcade: puts a car in a preview slot, restarting the slot's upload when the car changes. */
extern char g_gtos_car_preview_selected[];

void carcade_select_car_slot(int car, int slot)
{
    char *selected;

    selected = g_gtos_car_preview_selected + slot;
    if (*selected != car) {
        *selected = car;
        g_gtos_car_preview_stage[slot] = 0;
    }
}
extern signed char k_gtos_arcade_car_slot_map[][4];
extern struct CarcadeSlot g_gtos_carcade_slots[][4];
extern char g_gtos_ui_blink_phase[];
extern struct CarcadeTexHdr g_gtos_p1_car_tex_buf;
extern struct CarcadeTexHdr g_gtos_p2_car_tex_buf;
void *gtzip_decompress(void *, void *, int);
void load_texture_page(u_char *data, int tpage);
void load_car_clut(unsigned char *, int, int);
void car_model_relocate(char *base, unsigned int clut);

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
            if (((unsigned char *)g_gtos_ui_blink_phase)[0] & 1) {
                break;
            }
            buf = &g_gtos_p1_car_tex_buf;
        } else {
            if ((((unsigned char *)g_gtos_ui_blink_phase)[0] & 1) == 0) {
                break;
            }
            buf = &g_gtos_p2_car_tex_buf;
        }
        sl = (struct CarcadeSlot *)((char *)g_gtos_carcade_slots + (idx * 20 + player * 80));
        gtzip_decompress(buf, (void *)sl->f0, sl->f4);
        g_gtos_car_preview_stage[player] = 6;
        break;
    }
    case 6:
        if (player == 0) {
            if (((unsigned char *)g_gtos_ui_blink_phase)[0] & 1) {
                break;
            }
            buf = &g_gtos_p1_car_tex_buf;
            tp = 21;
            cx = 384;
        } else {
            if ((((unsigned char *)g_gtos_ui_blink_phase)[0] & 1) == 0) {
                break;
            }
            buf = &g_gtos_p2_car_tex_buf;
            tp = 23;
            cx = 512;
        }
        cy = 256;
        load_texture_page((u_char *)buf, tp);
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
            if (((unsigned char *)g_gtos_ui_blink_phase)[0] & 1) {
                break;
            }
            buf = (struct CarcadeTexHdr *)g_gtos_p1_car_model_buf;
            tp = 21;
        } else {
            if ((((unsigned char *)g_gtos_ui_blink_phase)[0] & 1) == 0) {
                break;
            }
            buf = (struct CarcadeTexHdr *)g_gtos_p2_car_model_buf;
            tp = 23;
        }
        sl = (struct CarcadeSlot *)((char *)g_gtos_carcade_slots + (idx * 20 + player * 80));
        gtzip_decompress(buf, (void *)sl->f8, sl->f12);
        g_gtos_car_preview_stage[player] = 8;
        car_model_relocate((char *)buf, tp);
        break;
    }
    }
    g_gtos_car_preview_ready[player] = 1;
}
extern CarcadeIndex *g_gtos_carcade_index;
extern signed char g_gtos_carcade_read_state;
extern unsigned char g_gtos_cd_drive_ready_state;
void cd_read_start(void *buf, int lba, int size);
int cd_is_idle(void);
extern CdlFILE g_gtos_carcade_cd_file;
extern int g_gtos_carcade_base_lba;
extern char g_gtos_carcade_hdr_buf[];
void *archive_read_header(char *path, int *out_lba, void *buf, unsigned int size);
int cd_find_file(const char *name, CdlFILE *file);

void carcade_read_index(void)
{
    CarcadeIndex *index;
    int count;

    index = archive_read_header("carcade.dat", &g_gtos_carcade_base_lba, g_gtos_carcade_hdr_buf, 0x1000);
    count = index->count;
    g_gtos_carcade_index = index;
    printf("arcs = %d\n", count);
}

void carcade_read_entry(int entry, int buf)
{
    signed char *state;
    int lba;

    state = &g_gtos_carcade_read_state;
    switch (*state) {
    case CARCADE_START:
        if (cd_find_file("carcade.dat", &g_gtos_carcade_cd_file) == -1) {
            return;
        }
        lba = CdPosToInt(&g_gtos_carcade_cd_file.pos);
        cd_read_start(buf, lba + (g_gtos_carcade_index->entries[entry].offset >> 11),
                      g_gtos_carcade_index->entries[entry].size + 3 & ~3);
        *state = CARCADE_READING;
        return;
    case CARCADE_READING:
        if (cd_is_idle() != 0) {
            *state = CARCADE_DONE;
            if (g_gtos_cd_drive_ready_state != 0) {
                *state = CARCADE_START;
            }
        }
    }
}
