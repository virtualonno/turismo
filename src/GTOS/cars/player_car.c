#include "../gtos_internal.h"
#include "graphics/texture_sprite.h"
#include "../carcade.h"
#include <sys/types.h>
#include <stdio.h>
#include <libcd.h>
#include "car/car_decls.h"
#include "car/car_model_load.h"
#include "cd/cd_decls.h"
#include "../gtos_data_externs.h"

static CarcadeIndex *s_carcade_index;
static CdlFILE g_gtos_carcade_cd_file;
static signed char s_carcade_read_state;
static int g_gtos_carcade_base_lba;
static signed char s_carcade_load_slot;
static signed char s_carcade_load_part;
static char s_car_preview_selected[2];
static signed char g_gtos_car_preview_ready[2];
static signed char s_car_preview_stage[2];
static unsigned char *s_preview_movie_disp_buf;
static unsigned char *s_preview_movie_dec_buf;
static signed char s_arcade_exit_action;
static signed char s_arcade_xa_active;
static short s_carcade_bank_status;
static signed char s_mc_bg_tint_mode;

asm("\t.globl\tg_gtos_carcade_index\n"
    "g_gtos_carcade_index = s_carcade_index\n"
    "\t.globl\tg_gtos_carcade_read_state\n"
    "g_gtos_carcade_read_state = s_carcade_read_state\n"
    "\t.globl\tg_gtos_carcade_stream_state_eu\n"
    "g_gtos_carcade_stream_state_eu = s_carcade_read_state\n"
    "\t.globl\tg_gtos_carcade_load_slot\n"
    "g_gtos_carcade_load_slot = s_carcade_load_slot\n"
    "\t.globl\tg_gtos_carcade_stream_slot_eu\n"
    "g_gtos_carcade_stream_slot_eu = s_carcade_load_slot\n"
    "\t.globl\tg_gtos_carcade_load_part\n"
    "g_gtos_carcade_load_part = s_carcade_load_part\n"
    "\t.globl\tg_gtos_carcade_stream_substep_eu\n"
    "g_gtos_carcade_stream_substep_eu = s_carcade_load_part\n"
    "\t.globl\tg_gtos_car_preview_selected\n"
    "g_gtos_car_preview_selected = s_car_preview_selected\n"
    "\t.globl\tg_gtos_car_preview_stage\n"
    "g_gtos_car_preview_stage = s_car_preview_stage\n"
    "\t.globl\tg_gtos_preview_movie_disp_buf\n"
    "g_gtos_preview_movie_disp_buf = s_preview_movie_disp_buf\n"
    "\t.globl\tg_gtos_course_movie_disp_buf_eu\n"
    "g_gtos_course_movie_disp_buf_eu = s_preview_movie_disp_buf\n"
    "\t.globl\tg_gtos_preview_movie_dec_buf\n"
    "g_gtos_preview_movie_dec_buf = s_preview_movie_dec_buf\n"
    "\t.globl\tg_gtos_course_movie_dec_buf_eu\n"
    "g_gtos_course_movie_dec_buf_eu = s_preview_movie_dec_buf\n"
    "\t.globl\tg_gtos_course_movie_dec_buf_us\n"
    "g_gtos_course_movie_dec_buf_us = s_preview_movie_dec_buf\n"
    "\t.globl\tg_gtos_arcade_exit_action\n"
    "g_gtos_arcade_exit_action = s_arcade_exit_action\n"
    "\t.globl\tg_gtos_arcade_xa_active\n"
    "g_gtos_arcade_xa_active = s_arcade_xa_active\n"
    "\t.globl\tg_gtos_carcade_bank_status\n"
    "g_gtos_carcade_bank_status = s_carcade_bank_status\n"
    "\t.globl\tg_gtos_mc_bg_tint_mode\n"
    "g_gtos_mc_bg_tint_mode = s_mc_bg_tint_mode\n");


void draw_player_car(int ot, int x, int y, int player, int colour, int angle, int z, int flags)
{
    int tpage;
    char *model;
    int clut;

    if (g_gtos_car_preview_ready[player] == 0) {
        draw_sprite_scaled(&g_gtos_car_spinner_sprite, (char *)ot, x - ((unsigned int)g_gtos_car_spinner_sprite.w >> 1), y, 0x80, 0x80);
    } else {
        if (s_car_preview_stage[player] == 8) {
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

void carcade_select_car_slot(int car, int slot)
{
    char *selected;

    selected = s_car_preview_selected + slot;
    if (*selected != car) {
        *selected = car;
        s_car_preview_stage[slot] = 0;
    }
}

void carcade_upload_car_step(int maker, int car_slot, int player)
{
    int idx = k_gtos_arcade_car_slot_map[maker][car_slot];
    struct CarcadeTexHdr *buf;
    int tp, cx, cy, n, i;

    if (g_gtos_carcade_slots[player][idx].ready == 0) {
        g_gtos_car_preview_ready[player] = 0;
        return;
    }
    switch (s_car_preview_stage[player]) {
    case 0:
        s_car_preview_stage[player] = 1;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    {
        signed char *p = &s_car_preview_stage[player];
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
        gtzip_decompress(buf, (unsigned char *)sl->texture_addr, sl->texture_unpacked_size);
        s_car_preview_stage[player] = 6;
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
        load_texture_page((CarTexture *)buf, tp);
        n = buf->count;
        for (i = 0; i < n; i++) {
            load_car_clut((CarTexture *)buf, (cx >> 4) | (cy << 6), i);
            cy += 4;
        }
        s_car_preview_stage[player] = 7;
        break;
    case 7:
    {
        struct CarcadeSlot *sl;
        if (player == 0) {
            if (g_gtos_ui_blink_phase & 1) {
                break;
            }
            buf = (struct CarcadeTexHdr *)g_gtos_p1_car_model_buf;
            tp = 21;
        } else {
            if ((g_gtos_ui_blink_phase & 1) == 0) {
                break;
            }
            buf = (struct CarcadeTexHdr *)g_gtos_p2_car_model_buf;
            tp = 23;
        }
        sl = (struct CarcadeSlot *)((char *)g_gtos_carcade_slots + (idx * 20 + player * 80));
        gtzip_decompress(buf, (unsigned char *)sl->model_addr, sl->model_unpacked_size);
        s_car_preview_stage[player] = 8;
        car_model_relocate((char *)buf, tp);
        break;
    }
    }
    g_gtos_car_preview_ready[player] = 1;
}

void carcade_read_index(void)
{
    CarcadeIndex *index;
    int count;

    index = archive_read_header("carcade.dat", &g_gtos_carcade_base_lba, g_gtos_carcade_hdr_buf, 0x1000);
    count = index->count;
    s_carcade_index = index;
    printf("arcs = %d\n", count);
}

void carcade_read_entry(int entry, int buf)
{
    signed char *state;
    int lba;

    state = &s_carcade_read_state;
    switch (*state) {
    case CARCADE_START:
        if (cd_find_file("carcade.dat", &g_gtos_carcade_cd_file) == -1) {
            return;
        }
        lba = CdPosToInt(&g_gtos_carcade_cd_file.pos);
        cd_read_start(buf, lba + (s_carcade_index->entries[entry].offset >> 11),
                      s_carcade_index->entries[entry].size + 3 & ~3);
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
