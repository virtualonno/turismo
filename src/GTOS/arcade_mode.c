#include "gtos_internal.h"
#include "gtos_state.h"
#include "gt_crt.h"
#include "gt_sound.h"
#include <sys/types.h>
#include <stdio.h>
#include "texture_sprite.h"
#include "gtos_internal.h"

extern const char g_mfr_car_afb7n[];
extern const char g_mfr_car_afc7n[];
extern const char g_mfr_car_altsn[];
extern const char g_mfr_car_amian[];
extern const char g_mfr_car_arodn[];
extern const char g_mfr_car_cc67n[];
extern const char g_mfr_car_ccamn[];
extern const char g_mfr_car_ccrcn[];
extern const char g_mfr_car_ccrvn[];
extern const char g_mfr_car_dcphn[];
extern const char g_mfr_car_dvpgn[];
extern const char g_mfr_car_dvprn[];
extern const char g_mfr_car_hcvon[];
extern const char g_mfr_car_hinrn[];
extern const char g_mfr_car_hnssn[];
extern const char g_mfr_car_hprvn[];
extern const char g_mfr_car_ld7cn[];
extern const char g_mfr_car_ld7vn[];
extern const char g_mfr_car_mecln[];
extern const char g_mfr_car_mfton[];
extern const char g_mfr_car_mgntn[];
extern const char g_mfr_car_mlnnn[];
extern const char g_mfr_car_mmgrn[];
extern const char g_mfr_car_n18nn[];
extern const char g_mfr_car_npron[];
extern const char g_mfr_car_nr34n[];
extern const char g_mfr_car_ns23n[];
extern const char g_mfr_car_nzxsn[];
extern const char g_mfr_car_sipbn[];
extern const char g_mfr_car_sipdn[];
extern const char g_mfr_car_slgan[];
extern const char g_mfr_car_slgbn[];
extern const char g_mfr_car_tcegn[];
extern const char g_mfr_car_tmr2n[];
extern const char g_mfr_car_tsoan[];
extern const char g_mfr_car_tspnn[];
extern const char g_mfr_car_ttron[];
extern const char g_mfr_car_vcrbn[];
extern const char g_mfr_car_vgr5n[];
extern const char g_mfr_car_vgrfn[];

static signed char g_gtos_car_spinner_frame = 0;

#if defined(VERSION_US) || defined(VERSION_EU)
const char *k_gtos_arcade_maker_car_codes[10][4] = {
    { g_mfr_car_nr34n, g_mfr_car_nzxsn, g_mfr_car_n18nn, g_mfr_car_npron },
    { g_mfr_car_hnssn, g_mfr_car_hprvn, g_mfr_car_hinrn, g_mfr_car_hcvon },
    { g_mfr_car_afb7n, g_mfr_car_afc7n, g_mfr_car_amian, g_mfr_car_arodn },
    { g_mfr_car_mgntn, g_mfr_car_mecln, g_mfr_car_mfton, g_mfr_car_mmgrn },
    { g_mfr_car_ld7cn, g_mfr_car_ld7vn, g_mfr_car_ld7cn, g_mfr_car_ld7cn },
    { g_mfr_car_ccamn, g_mfr_car_ccrcn, g_mfr_car_ccrvn, g_mfr_car_cc67n },
    { g_mfr_car_tspnn, g_mfr_car_tcegn, g_mfr_car_tmr2n, g_mfr_car_tsoan },
    { g_mfr_car_sipbn, g_mfr_car_slgbn, g_mfr_car_sipdn, g_mfr_car_slgan },
    { g_mfr_car_dcphn, g_mfr_car_dvpgn, g_mfr_car_dvprn, g_mfr_car_dvprn },
    { g_mfr_car_vcrbn, g_mfr_car_vgr5n, g_mfr_car_vgrfn, g_mfr_car_vgrfn },
};
TextureSprite g_gtos_car_spinner_sprite = { 0x1f, 0, 0x7cfd90d8, 32, 32, (32 << 16) | 32 };
unsigned int k_gtos_car_spinner_uvcluts[] = {
    0x7cfd90d8, 0x7cfe90d8, 0x7cff90d8, 0x7d3c90d8,
    0x7d3d90d8, 0x7d3e90d8, 0x7d3f90d8, 0x7d7c90d8,
    0x7d7d90d8, 0x7d7e90d8, 0x7d7f90d8, 0x7dbc90d8,
    0x7dbd90d8
};
#else
const char *k_gtos_arcade_maker_car_codes[10][4] = {
    { g_mfr_car_sipbn, g_mfr_car_slgbn, g_mfr_car_sipdn, g_mfr_car_slgan },
    { g_mfr_car_tspnn, g_mfr_car_tcegn, g_mfr_car_tmr2n, g_mfr_car_ttron },
    { g_mfr_car_nr34n, g_mfr_car_ns23n, g_mfr_car_n18nn, g_mfr_car_npron },
    { g_mfr_car_hnssn, g_mfr_car_hprvn, g_mfr_car_hinrn, g_mfr_car_hcvon },
    { g_mfr_car_afb7n, g_mfr_car_afc7n, g_mfr_car_amian, g_mfr_car_altsn },
    { g_mfr_car_mgntn, g_mfr_car_mlnnn, g_mfr_car_mfton, g_mfr_car_mmgrn },
    { g_mfr_car_ld7cn, g_mfr_car_ld7vn, g_mfr_car_ld7cn, g_mfr_car_ld7cn },
    { g_mfr_car_ccamn, g_mfr_car_ccrcn, g_mfr_car_ccrvn, g_mfr_car_ccrvn },
    { g_mfr_car_dcphn, g_mfr_car_dvpgn, g_mfr_car_dvprn, g_mfr_car_dvprn },
    { g_mfr_car_vcrbn, g_mfr_car_vgr5n, g_mfr_car_vgrfn, g_mfr_car_vgrfn },
};
TextureSprite g_gtos_car_spinner_sprite = { 0x1f, 0, 0x7dfcc0d8, 32, 32, (32 << 16) | 32 };
unsigned int k_gtos_car_spinner_uvcluts[] = {
    0x7dfcc0d8, 0x7dfdc0d8, 0x7dfec0d8, 0x7dffc0d8,
    0x7e3cc0d8, 0x7e3dc0d8, 0x7e3ec0d8, 0x7e3fc0d8,
    0x7e7cc0d8, 0x7e7dc0d8, 0x7e7ec0d8, 0x7e7fc0d8,
    0x7ebcc0d8
};
#endif

int arcade_car_index(int maker_index, int car_slot)
{
    return car_code_index(k_gtos_arcade_maker_car_codes[maker_index][car_slot]);
}

#if defined(VERSION_US) || defined(VERSION_EU)
const char g_mfr_car_vgrfn[8] = "vgrfn";
const char g_mfr_car_vgr5n[8] = "vgr5n";
const char g_mfr_car_vcrbn[8] = "vcrbn";
const char g_mfr_car_dvprn[8] = "dvprn";
const char g_mfr_car_dvpgn[8] = "dvpgn";
const char g_mfr_car_dcphn[8] = "dcphn";
const char g_mfr_car_slgan[8] = "slgan";
const char g_mfr_car_sipdn[8] = "sipdn";
const char g_mfr_car_slgbn[8] = "slgbn";
const char g_mfr_car_sipbn[8] = "sipbn";
const char g_mfr_car_tsoan[8] = "tsoan";
const char g_mfr_car_tmr2n[8] = "tmr2n";
const char g_mfr_car_tcegn[8] = "tcegn";
const char g_mfr_car_tspnn[8] = "tspnn";
const char g_mfr_car_cc67n[8] = "cc67n";
const char g_mfr_car_ccrvn[8] = "ccrvn";
const char g_mfr_car_ccrcn[8] = "ccrcn";
const char g_mfr_car_ccamn[8] = "ccamn";
const char g_mfr_car_ld7vn[8] = "ld7vn";
const char g_mfr_car_ld7cn[8] = "ld7cn";
const char g_mfr_car_mmgrn[8] = "mmgrn";
const char g_mfr_car_mfton[8] = "mfton";
const char g_mfr_car_mecln[8] = "mecln";
const char g_mfr_car_mgntn[8] = "mgntn";
const char g_mfr_car_arodn[8] = "arodn";
const char g_mfr_car_amian[8] = "amian";
const char g_mfr_car_afc7n[8] = "afc7n";
const char g_mfr_car_afb7n[8] = "afb7n";
const char g_mfr_car_hcvon[8] = "hcvon";
const char g_mfr_car_hinrn[8] = "hinrn";
const char g_mfr_car_hprvn[8] = "hprvn";
const char g_mfr_car_hnssn[8] = "hnssn";
const char g_mfr_car_npron[8] = "npron";
const char g_mfr_car_n18nn[8] = "n18nn";
const char g_mfr_car_nzxsn[8] = "nzxsn";
const char g_mfr_car_nr34n[8] = "nr34n";
#else
const char g_mfr_car_vgrfn[8] = "vgrfn";
const char g_mfr_car_vgr5n[8] = "vgr5n";
const char g_mfr_car_vcrbn[8] = "vcrbn";
const char g_mfr_car_dvprn[8] = "dvprn";
const char g_mfr_car_dvpgn[8] = "dvpgn";
const char g_mfr_car_dcphn[8] = "dcphn";
const char g_mfr_car_ccrvn[8] = "ccrvn";
const char g_mfr_car_ccrcn[8] = "ccrcn";
const char g_mfr_car_ccamn[8] = "ccamn";
const char g_mfr_car_ld7vn[8] = "ld7vn";
const char g_mfr_car_ld7cn[8] = "ld7cn";
const char g_mfr_car_mmgrn[8] = "mmgrn";
const char g_mfr_car_mfton[8] = "mfton";
const char g_mfr_car_mlnnn[8] = "mlnnn";
const char g_mfr_car_mgntn[8] = "mgntn";
const char g_mfr_car_altsn[8] = "altsn";
const char g_mfr_car_amian[8] = "amian";
const char g_mfr_car_afc7n[8] = "afc7n";
const char g_mfr_car_afb7n[8] = "afb7n";
const char g_mfr_car_hcvon[8] = "hcvon";
const char g_mfr_car_hinrn[8] = "hinrn";
const char g_mfr_car_hprvn[8] = "hprvn";
const char g_mfr_car_hnssn[8] = "hnssn";
const char g_mfr_car_npron[8] = "npron";
const char g_mfr_car_n18nn[8] = "n18nn";
const char g_mfr_car_ns23n[8] = "ns23n";
const char g_mfr_car_nr34n[8] = "nr34n";
const char g_mfr_car_ttron[8] = "ttron";
const char g_mfr_car_tmr2n[8] = "tmr2n";
const char g_mfr_car_tcegn[8] = "tcegn";
const char g_mfr_car_tspnn[8] = "tspnn";
const char g_mfr_car_slgan[8] = "slgan";
const char g_mfr_car_sipdn[8] = "sipdn";
const char g_mfr_car_slgbn[8] = "slgbn";
const char g_mfr_car_sipbn[8] = "sipbn";
#endif

extern signed char g_gtos_arcade_car_color_cnt[][4];
static int g_gtos_arcade_seq_inst_bank;
static struct GtosSequence g_gtos_arcade_bgm_sequence;
static struct SeqBank *g_gtos_arcade_seq_bank;
static signed char g_gtos_arcade_seq_playing;

int arcade_car_color_count(int maker_index, int car_slot)
{
    return g_gtos_arcade_car_color_cnt[maker_index][car_slot];
}

void arcade_midi_stop(void)
{
    const char *msg;
    signed char *v2;
    int v3;

    msg = "stop midi.\n";
    printf(msg);
    v2 = &g_gtos_arcade_seq_playing;
    v3 = *v2;
    if (v3 != 0) {
        seq_stop(&g_gtos_arcade_bgm_sequence);
    }
    *v2 = 0;
    printf(msg);
}

void arcade_midi_start(int track_index)
{
    signed char *st = &g_gtos_arcade_seq_playing;
    struct GtosSequence *buf;
    printf("start midi %d.\n", track_index);
    if (*st != 0) {
        seq_stop(&g_gtos_arcade_bgm_sequence);
    }
    buf = &g_gtos_arcade_bgm_sequence;
    seq_open(buf, &g_gtos_arcade_seq_bank->entries[track_index], (struct InstBank *)g_gtos_arcade_seq_inst_bank);
    seq_play(buf);
    *st = 1;
    printf("start midi %d.\n", track_index);
}

void arcade_cursor_anim_tick(void)
{
    signed char *frame = &g_gtos_car_spinner_frame;

    ++*frame;
    if (*frame >= 13)
        *frame = 0;
    g_gtos_car_spinner_sprite.uvclut = k_gtos_car_spinner_uvcluts[*frame];
}

#include "gt_crt.h"
#include "archive.h"
#include "carcade.h"
#include "sequence_bank.h"

struct InstBank;
extern char g_gtos_arcade_inst_bank_buf[];

static void arcade_load_seq_bank(void)
{
    char *bank_buf;

    bank_buf = g_gtos_arcade_inst_bank_buf;
    load_seq_bank((struct InstBank *)bank_buf, g_gtos_arcade_inst_bank_buf + 28672, 0x1000);
    g_gtos_arcade_seq_inst_bank = (int)bank_buf;
}

#if defined(VERSION_US)
extern TextureSprite g_gtos_arcade_maker_sprites_us[12];
unsigned char g_gtos_lang_badge_uv_table_us[32] = {
    0x00, 0x00, 0x30, 0x00, 0x60, 0x00, 0x90, 0x00,
    0xc0, 0x00, 0x00, 0x10, 0x30, 0x10, 0x60, 0x10,
    0x90, 0x10, 0xc0, 0x10, 0x00, 0x20, 0x30, 0x20,
    0x60, 0x20, 0x90, 0x20, 0xc0, 0x20, 0x00, 0x30,
};
extern unsigned char g_gtos_us_session_state_base[];
#define MENU_SPRITES g_gtos_arcade_maker_sprites_us
#define LANG_UV_TBL g_gtos_lang_badge_uv_table_us
#define CFG_BASE g_gtos_us_session_state_base
#elif defined(VERSION_EU)
extern TextureSprite g_gtos_arcade_maker_sprites_eu[];
unsigned char g_gtos_lang_badge_uv_table_eu[32] = {
    0x00, 0x00, 0x30, 0x00, 0x60, 0x00, 0x90, 0x00,
    0xc0, 0x00, 0x00, 0x10, 0x30, 0x10, 0x60, 0x10,
    0x90, 0x10, 0xc0, 0x10, 0x00, 0x20, 0x30, 0x20,
    0x60, 0x20, 0x90, 0x20, 0xc0, 0x20, 0x00, 0x30,
};
extern unsigned char g_gtos_eu_session_state_base[];
#define MENU_SPRITES g_gtos_arcade_maker_sprites_eu
#define LANG_UV_TBL g_gtos_lang_badge_uv_table_eu
#define CFG_BASE g_gtos_eu_session_state_base
#endif

extern TextureSprite g_gtos_arcade_drivetrain_sprites[4];
extern signed char g_gtos_arcade_car_color_cnt[10][4];
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern TextureSprite g_gtos_arcade_jp_class_sprs[3];
#endif
extern TextureSprite g_gtos_arcade_mode_banner_sprs[3];
extern char g_gtos_arcade_seq_bank_buf[];
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern int g_gtos_arcade_archive_size;
#else
extern unsigned char g_gtos_us_selected_language;
extern char g_gtos_localized_course_str_buf[];
extern char g_gtos_loc_strings_buf[];
#endif

void arcade_load_assets(void)
{
    short xs[3] = { 864, 864, 832 };
    short ys[3] = { 256, 344, 384 };
    int fd;
    int file;
    int i;
    int cx, cy, tx, ty;

    cd_set_mode(0x80);
    carcade_read_index();
    fd = cd_load_file_retry((char *)crt_getenv((int)"arcade.file"), (int)g_gtos_arcade_archive_buf, 0, 0);

#if defined(VERSION_US) || defined(VERSION_EU)
    arc_unpack_entry(fd, 0x48, g_gtos_p1_car_model_buf, 0);
    load_tim(g_gtos_p1_car_model_buf, 0x00f003c0, -1, 0x006003c0, -1, 1);
    arc_unpack_entry(fd, 0x2f, g_gtos_p1_car_model_buf, 0);
    load_tim(g_gtos_p1_car_model_buf, 0x00ff0300, -1, 0x00000300, -1, 1);
    arc_unpack_entry(fd, 0x4a, g_gtos_p1_car_model_buf, 0);
    load_tim(g_gtos_p1_car_model_buf, 0x01f003c0, -1, 0x010003c0, -1, 1);
    arc_unpack_entry(fd, 0x49, g_gtos_p1_car_model_buf, 0);
    load_tim(g_gtos_p1_car_model_buf, 0x01f00240, -1, 0x01000240, -1, 1);
    file = 0x4b;
#else
    arc_unpack_entry(fd, 0x2e, g_gtos_p1_car_model_buf, 0);
    load_tim(g_gtos_p1_car_model_buf, 0x00ff0300, -1, 0x00000300, -1, 1);
    arc_unpack_entry(fd, 0x36, g_gtos_p1_car_model_buf, 0);
    load_tim(g_gtos_p1_car_model_buf, 0x01f003c0, -1, 0x010003c0, -1, 1);
    arc_unpack_entry(fd, 0x35, g_gtos_p1_car_model_buf, 0);
    load_tim(g_gtos_p1_car_model_buf, 0x01f00240, -1, 0x01000240, -1, 1);
    file = 0x37;
#endif
    {
        TextureSprite *spr = (TextureSprite *)g_gtos_arcade_course_sprs;
        int col;
        for (i = 0; i < 8; i++) {
            arc_unpack_entry(fd, file, g_gtos_p1_car_model_buf, 0);
            col = i & 3;
            cx = (col << 4) + 896;
            cy = (i >> 2) + 504;
            tx = (col << 5) + 704;
            ty = ((i & 4) >> 2) * 88 + 256;
            load_tim(g_gtos_p1_car_model_buf, cx | (cy << 16), -1, tx | (ty << 16), -1, 1);
            spr[i].tpage = (col >> 1) + 27;
            spr[i].uvclut = ((tx << 2) & 0xff) | ((ty & 0xff) << 8) | (((cx >> 4) | (cy << 6)) << 16);
            spr[i].w = 120;
            spr[i].h = 88;
            spr[i].wh = (88 << 16) | 120;
            file++;
        }
    }
#if defined(VERSION_US) || defined(VERSION_EU)
    file = 0x53;
#else
    file = 0x3f;
#endif
    {
        TextureSprite *spr = (TextureSprite *)g_gtos_arcade_bonus_course_sprs;
        /* xs[3] and ys[3] sit 8 bytes apart in the frame; step through both via xp[i] and xp[i + 4]. */
        short *xp = xs;
        for (i = 0; i < 3; i++) {
            arc_unpack_entry(fd, file, g_gtos_p1_car_model_buf, 0);
            tx = xp[i];
            ty = xp[i + 4];
            load_tim(g_gtos_p1_car_model_buf, 928 | ((i + 432) << 16), -1, tx | (ty << 16), -1, 1);
            spr[i].tpage = 29;
            spr[i].uvclut = ((tx << 2) & 0xff) | ((ty & 0xff) << 8) | ((0x3a | ((i + 432) << 6)) << 16);
            spr[i].w = 120;
            spr[i].h = 88;
            spr[i].wh = (88 << 16) | 120;
            file++;
        }
    }

#if defined(VERSION_US) || defined(VERSION_EU)
    {
        unsigned char *table_base = CFG_BASE;
        __asm__ volatile ("" : "=r"(table_base) : "0"(table_base));
        if ((unsigned char)((GtosSpuState *)table_base)->selected_language == 0) {
            MENU_SPRITES[0] = MENU_SPRITES[10];
        }
        if ((unsigned char)((GtosSpuState *)table_base)->selected_language >= 2) {
            unsigned char *session_cfg;
            TextureSprite *spr;
            int tp15;
            unsigned int mask;
            i = 0;
            tp15 = 15;
            mask = 0xffff0000;
            session_cfg = table_base;
            table_base = LANG_UV_TBL;
            spr = g_gtos_arcade_drivetrain_sprites;
            for (; i < 4; i++) {
                int idx;
                unsigned char *uv;
                spr[i].tpage = tp15;
                idx = (i << 1) + (((unsigned char)((GtosSpuState *)session_cfg)->selected_language - 2) << 3);
                uv = (unsigned char *)(idx + (int)table_base);
                spr[i].uvclut = (spr[i].uvclut & mask) | (uv[0] | (((uv[1] + 96) & 0xff) << 8));
            }
        }
    }

    {
        char *buf;
        TextureSprite *spr;
        i = 0;
        buf = g_gtos_p1_car_model_buf;
        spr = g_gtos_arcade_mode_banner_sprs;
        file = (g_gtos_us_selected_language + 1) * 3 + 0x30;
        for (; i < 3; i++) {
            int m1 = -1;
            int one = 1;
            arc_unpack_entry(fd, file, buf, 0);
            cx = ((i & 3) << 4) + 896;
            cy = (i >> 2) + 506;
            ty = i * 25;
            load_tim(buf, cx | (cy << 16), -1, 960 | (ty << 16), m1, one);
            spr[i].tpage = 15;
            spr[i].uvclut = ((ty & 0xff) << 8) | (((cx >> 4) | (cy << 6)) << 16);
            spr[i].w = 208;
            spr[i].h = 25;
            spr[i].wh = (25 << 16) | 208;
            file++;
        }
        arc_unpack_entry(fd, 0x56, buf, 0);
        load_tim(buf, 0x01f00380, -1, 0x01000340, -1, 1);
    }

    arc_unpack_entry(fd, 0x58, g_gtos_arcade_seq_bank_buf, 0);
#else
    file = 0x2f;
    {
        TextureSprite *spr = g_gtos_arcade_mode_banner_sprs;
        for (i = 0; i < 3; i++) {
            arc_unpack_entry(fd, file, g_gtos_p1_car_model_buf, 0);
            cx = ((i & 3) << 4) + 896;
            cy = (i >> 2) + 506;
            ty = i * 25;
            load_tim(g_gtos_p1_car_model_buf, cx | (cy << 16), -1, 960 | (ty << 16), -1, 1);
            spr[i].tpage = 15;
            spr[i].uvclut = ((ty & 0xff) << 8) | (((cx >> 4) | (cy << 6)) << 16);
            spr[i].w = 208;
            spr[i].h = 25;
            spr[i].wh = (25 << 16) | 208;
            file++;
        }
    }

    file = 0x32;
    {
        int m1_l4;
        TextureSprite *spr;
        i = 0;
        m1_l4 = -1;
        spr = g_gtos_arcade_jp_class_sprs;
        for (; i < 3; i++) {
            int one = 1;
            arc_unpack_entry(fd, file, g_gtos_p1_car_model_buf, 0);
            cx = ((i & 3) << 4) + 896;
            cy = (i >> 2) + 507;
            ty = i * 32;
            load_tim(g_gtos_p1_car_model_buf, cx | (cy << 16), -1, 1012 | (ty << 16), m1_l4, one);
            spr[i].tpage = 15;
            { int uv = ((ty & 0xff) << 8) | 0xd0; spr[i].uvclut = uv | (((cx >> 4) | (cy << 6)) << 16); }
            spr[i].w = 48;
            spr[i].h = 32;
            spr[i].wh = (32 << 16) | 48;
            file++;
        }
    }

    arc_unpack_entry(fd, 0x42, g_gtos_p1_car_model_buf, 0);
    load_tim(g_gtos_p1_car_model_buf, 0x01f00380, -1, 0x01000340, -1, 1);
    arc_unpack_entry(fd, 0x43, g_gtos_arcade_seq_bank_buf, 0);
#endif
    {
        void *base = seq_bank_relocate((struct SeqBank *)g_gtos_arcade_seq_bank_buf);
        int data_last;
        int *qp;
#if defined(VERSION_US) || defined(VERSION_EU)
        int lang_off;

        g_gtos_arcade_seq_bank = base;
        g_gtos_arcade_seq_playing = 0;
        lang_off = (g_gtos_us_selected_language + 1) << 1;
        arc_unpack_entry(fd, lang_off + 0x59, g_gtos_localized_course_str_buf, 0);
        arc_unpack_entry(fd, lang_off + 0x5a, g_gtos_loc_strings_buf, 0);

        data_last = ((ArchiveHeader *)g_gtos_arcade_archive_buf)->entries[47].offset;
#else
        g_gtos_arcade_seq_bank = base;
        g_gtos_arcade_seq_playing = 0;
        data_last = g_gtos_arcade_archive_size;
#endif
        {
            int align_base = (int)(g_gtos_arcade_inst_bank_buf + 0x7000) + 3;
            g_gtos_arcade_file_archive = fd;
            data_last += align_base;
        }
        data_last &= -4;
        i = 0x20000;
        ty = data_last + i;
        g_gtos_carcade_p1_stage_buf = data_last;
        g_gtos_carcade_p2_stage_buf = ty;
        printf("data top  adr = %x\n", g_gtos_arcade_archive_buf);
        printf("data last adr = %x\n", data_last);
        printf("temp  1st adr = %x\n", ty);
        printf("temp last adr = %x\n", data_last + 0x40000);

        data_last = ty + i;
        tx = 0;
        qp = (int *)g_gtos_preview_movie_ring_q;
        do {
            printf("movie read queue  %d : <%x>\n", tx, data_last);
            *qp = data_last;
            data_last += 0x2760;
            tx++;
            qp++;
        } while (tx < 4);
        data_last = (data_last + 3) & -4;
        g_gtos_preview_movie_rl_buf = data_last;
        printf("movie run level queue <%x>\n", data_last);
        g_gtos_preview_movie_dct_buf = data_last + 0x10000;
        printf("movie DCT queue <%x>\n", data_last + 0x10000);
        {
            signed char *row = &g_gtos_arcade_car_color_cnt[0][0];
            for (tx = 0; tx < 10; tx++) {
                signed char *p;
                ty = 0;
                p = row;
                for (; ty < 4; ty++) {
                    *p++ = car_color_count(arcade_car_index(tx, ty));
                }
                row += 4;
            }
        }
    }
}

#include "menu_command.h"

extern char *k_gtos_course_id_strs_normal[];
extern char *k_gtos_course_id_strs_hifi[];
extern signed char g_gtos_exec_arcade_mode;
extern signed char g_gtos_exec_course_id;
extern signed char g_gtos_exec_difficulty;
extern unsigned short g_gtos_exec_p1_car_id;
extern signed char g_gtos_exec_p1_car_color;
extern signed char g_gtos_exec_p1_gear_type;
extern signed char g_gtos_exec_p1_drift_flag;
extern unsigned short g_gtos_exec_p2_car_id;
extern signed char g_gtos_exec_p2_car_color;
extern signed char g_gtos_exec_p2_gear_type;
extern signed char g_gtos_exec_p2_drift_flag;
#if defined(VERSION_US) || defined(VERSION_EU)
int machine_name(int);
#else
int car_display_name(int);
#endif

static void arcade_setup_race(void)
{
    signed char *dst = &g_gtos_exec_course_id;
    signed char mode = g_gtos_menu_cmd.mode;
    g_gtos_exec_arcade_mode = mode;
    g_gtos_exec_difficulty = g_gtos_menu_cmd.selection;
    if (mode == 6) {
        *dst = course_index((int)k_gtos_course_id_strs_hifi[g_gtos_menu_cmd.course]);
    } else {
        *dst = course_index((int)k_gtos_course_id_strs_normal[g_gtos_menu_cmd.course]);
    }
    g_gtos_exec_p1_car_id = arcade_car_index(g_gtos_menu_cmd.maker[0], g_gtos_menu_cmd.model[0]);
    g_gtos_exec_p2_car_id = arcade_car_index(g_gtos_menu_cmd.maker[1], g_gtos_menu_cmd.model[1]);
#if defined(VERSION_US) || defined(VERSION_EU)
    printf("1p machine <%s>\n", (char *)machine_name(g_gtos_exec_p1_car_id));
#else
    printf("1p machine <%s>\n", (char *)car_display_name(g_gtos_exec_p1_car_id));
#endif
    g_gtos_exec_p1_gear_type = g_gtos_menu_cmd.gear[0];
    g_gtos_exec_p2_gear_type = g_gtos_menu_cmd.gear[1];
    g_gtos_exec_p1_car_color = g_gtos_menu_cmd.car_color[0];
    g_gtos_exec_p2_car_color = g_gtos_menu_cmd.car_color[1];
    g_gtos_exec_p1_drift_flag = g_gtos_menu_cmd.setting[0] != 0;
    g_gtos_exec_p2_drift_flag = g_gtos_menu_cmd.setting[1] != 0;
}

extern char g_gtos_quick_arcade_screen[];
extern struct GTScreenDescriptor g_gtos_root_screen;

static void arcade_load_seq_bank(void);
void arcade_load_assets(void);
static void arcade_setup_race(void);

enum {
    ARCADE_CMD_EXIT = 0,
    ARCADE_CMD_RACE = 1,
    ARCADE_CMD_ENDING = 2
};

int arcade_mode_run(void)
{
    int result = -1;
    char *command;

    printf("arc main loop\n");
    command = &g_gtos_menu_cmd.command;
    *command = ARCADE_CMD_EXIT;
    root_screen_set_child((int)g_gtos_quick_arcade_screen);
    menu_first_screen((struct MenuContext *)g_gtos_menu_ctx_storage, &g_gtos_root_screen);
    arcade_load_seq_bank();
    arcade_load_assets();
    music_file_init();
    cd_pause(1);
    menu_run();
    cd_pause(1);
    printf("stoped music\n");
    switch (*command) {
    case ARCADE_CMD_ENDING:
        printf("com :ending\n");
        result = 1;
        break;
    case ARCADE_CMD_RACE:
        arcade_setup_race();
        printf("com : race\n");
        result = 0;
        break;
    case ARCADE_CMD_EXIT:
        printf("com : exit\n");
        break;
    }
    return result;
}
