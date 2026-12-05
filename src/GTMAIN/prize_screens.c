#include <sys/types.h>
#include <libgte.h>
#include <stdio.h>
#include "gt_crt.h"
#include "gt_screen_descriptor.h"
#include "machine_get.h"
#include "race_font.h"
#include "race_menu_root.h"
#include "gtmain_internal.h"

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtmain_str_ordinal_1st[];
extern char k_gtmain_str_ordinal_2nd[];
extern char k_gtmain_str_ordinal_3rd[];
extern char k_gtmain_str_ordinal_4th[];
extern char k_gtmain_str_ordinal_5th[];
extern char k_gtmain_str_ordinal_6th[];
extern char k_gtmain_str_ordinal_7th[];
char *g_gtmain_prize_rank_ptrs[] = {
    k_gtmain_str_ordinal_1st, k_gtmain_str_ordinal_2nd, k_gtmain_str_ordinal_3rd, k_gtmain_str_ordinal_4th,
    k_gtmain_str_ordinal_5th, k_gtmain_str_ordinal_6th, k_gtmain_str_ordinal_7th,
};
#endif

extern unsigned char g_gtmain_prize_credit_color_index;
int menu_palette_color(int index, int level);
void font_set_tint(unsigned int rgb);
int font_print_string(int ot, int x, int y, int text);

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_ordinal_1st_base[];
char *g_gtmain_prize_rank_ptrs[7] = {
    g_gtmain_str_ordinal_1st_base, g_gtmain_str_ordinal_1st_base + 4, g_gtmain_str_ordinal_1st_base + 8, g_gtmain_str_ordinal_1st_base + 12,
    g_gtmain_str_ordinal_1st_base + 16, g_gtmain_str_ordinal_1st_base + 20, g_gtmain_str_ordinal_1st_base + 24,
};
char credit_amount_colors[4] = { 2, 3, 2, 2 };

#else
char credit_amount_colors[4] = {
    0,
#if defined(VERSION_US) || defined(VERSION_EU)
    1,
#else
    0,
#endif
    2, 3,
};
#endif

/*
 * Draws text in a palette colour, brightening and sliding 144 px left into place
 * over its first 8 frames; a negative colour draws a credit amount's digits.
 */
void draw_text_slide_in(int ctx, int x, int y, char *text, int color, int brightness, int frames)
{
    int remaining;
    int level;
    int slid_x;

    if (frames > 8) {
        frames = 8;
    }
    remaining = 8 - frames;
    level = (brightness - brightness * remaining / 8) >> 1;
    slid_x = x + remaining * 18;
    if (color < 0) {
        font_set_tint(menu_palette_color(credit_amount_colors[g_gtmain_prize_credit_color_index], level));
        draw_fixed_number_text(ctx, slid_x, y, text, RACE_FONT_24);
    } else {
        font_set_tint(menu_palette_color(color, level));
        font_print_string(ctx, slid_x, y, text);
    }
}

void format_credit_amount(int n, char *s)
{
    char buf[32];
    int len;
    int cnt;
    int neg;
    int i;
    int q;

    len = 0;
#if defined(VERSION_US) || defined(VERSION_EU)
    cnt = 0;
#else
    cnt = 2;
#endif
    neg = 0;
    if (n < 0) {
        n = -n;
        neg = 1;
    }
#if defined(VERSION_US) || defined(VERSION_EU)
    if (n == 0) {
        *s++ = '0';
    } else
#else
    if (n != 0)
#endif
    {
        q = n / 10;
        for (i = 0; i < 16; i++) {
            buf[len++] = n + '0' - q * 10;
            n /= 10;
            q = n / 10;
            if (n == 0)
                break;
            if (++cnt >= 3) {
                cnt = 0;
                buf[len++] = ',';
            }
        }
        if (neg)
            *s++ = '-';
        for (i = len - 1; i >= 0; i--)
            *s++ = buf[i];
#if !defined(VERSION_US) && !defined(VERSION_EU)
        *s++ = '0';
#endif
    }
#if !defined(VERSION_US) && !defined(VERSION_EU)
    *s++ = '0';
#endif
    *s = 0;
}

extern struct GTScreenDescriptor g_gtmain_championship_congrats_screen;
extern struct GTScreenDescriptor g_gtmain_menu_exit_screen_desc;
extern char g_gtmain_menu_work_area[];

#define MENU (*(struct ResultState *)g_gtmain_menu_work_area)

enum {
    PRIZE_PHASE_ROW_1 = 54,
    PRIZE_PHASE_ROW_2 = 66,
    PRIZE_PHASE_ROW_3 = 78,
    PRIZE_PHASE_ROW_4 = 90,
    PRIZE_PHASE_COUNT_UP = 130,
    PRIZE_PHASE_READY = 170
};

asm("\t.extern\tg_gtmain_championship_congrats_screen, 28\n\t.extern\tg_gtmain_menu_work_area, 126976\n");

int prize_result_update(void)
{
    struct PadInput *pad = (struct PadInput *)g_gtmain_menu_runner_ptr;
    struct ResultState *menu;
    int result = 0;
    int step = 1;
    unsigned char flags;
    char *text;

    menu_bgm_poll();
    menu = &MENU;
    if (pad->valid) {
        switch (MENU.phase) {
        case PRIZE_PHASE_COUNT_UP:
            MENU.before -= MENU.rate;
            if (MENU.before < 0) {
                MENU.before = 0;
                MENU.phase++;
                menu_play_sfx(33);
            } else {
                menu_play_sfx((MENU.lang & 1) + 31);
                MENU.frames++;
                if (pad->held & 0x6000) {
                    step = 50;
                }
                if (MENU.frames >= 11) {
                    MENU.frames = 0;
                    MENU.rate += step;
                }
                if (pad->pressed & 0x9000) {
                    MENU.before = MENU.rate - 1;
                }
            }
            break;
        case PRIZE_PHASE_ROW_1:
        case PRIZE_PHASE_ROW_2:
        case PRIZE_PHASE_ROW_3:
        case PRIZE_PHASE_ROW_4:
            menu_play_sfx(1);
            menu->phase++;
            break;
        case PRIZE_PHASE_READY:
            if (pad->pressed & 0xff0f) {
                flags = menu->flags;
                if (flags & 1) {
                    text = (char *)&g_gtmain_championship_congrats_screen;
                } else if (flags & 2) {
                    machine_get_setup((MachineGetState *)menu->text, 0, &g_gtmain_menu_exit_screen_desc, 17, 0);
                    text = (char *)&machine_get_screen;
                } else {
                    text = (char *)&g_gtmain_menu_exit_screen_desc;
                }
                result = 3;
                menu_stack_push((struct GTScreenDescriptor *)text);
                menu_play_sfx(4);
            }
            break;
        default:
            menu->phase++;
            break;
        }
    }
    menu->lang++;
    if (menu->lang >= 4) {
        menu->lang = 0;
    }
    return result;
}
#undef MENU

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtmain_str_credit_unit[];
#endif
int fixed_number_text_width(int face, char *str);
void font_set_face(int font);
int font_string_width(int font, char *s);

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_loc_string_block[];
#endif

/* Draws a money amount and its unit, centred on x + 160. */
void draw_credit_amount(int ctx, int x, int y, int color, int brightness, int amount, int width, int dy, int frames)
{
    char digits[32];
    int digits_w;
    const char *unit;
    int unit_w;
    int half;
    int left;
    int line_y;
    int right;

    font_set_face(RACE_FONT_24);
    format_credit_amount(amount, digits);
    digits_w = fixed_number_text_width(RACE_FONT_24, digits);
#if defined(VERSION_US) || defined(VERSION_EU)
    unit = g_gtmain_loc_string_block + 0xa36;
#else
    unit = k_gtmain_str_credit_unit;
#endif
    unit_w = font_string_width(RACE_FONT_24, unit) + 8;
    half = (width + unit_w) >> 1;
    left = half + 160;
    line_y = y + dy;
    draw_text_slide_in(ctx, x + left - digits_w, line_y, digits, -1, brightness, frames);
    right = half - 160;
    draw_text_slide_in(ctx, x - right, line_y, unit, color, brightness, frames);
}

/* The prize screen: the race's placing, the credits before and gained, the
 * new total and the prompt, each sliding in on its own frame. */

#ifdef VERSION_WEST
extern char g_gtmain_str_press_any_button[];
extern char g_gtmain_str_total_credits[];
extern char g_gtmain_str_pole_position[];
#define STR_PRESS_ANY_BUTTON g_gtmain_str_press_any_button
#define STR_TOTAL_CREDIT     g_gtmain_str_total_credits
#define STR_POLE_POSITION    g_gtmain_str_pole_position
#else
extern char k_gtmain_str_press_any_button[];
extern char k_gtmain_str_total_credit[];
extern char k_gtmain_str_pole_position[];
#define STR_PRESS_ANY_BUTTON k_gtmain_str_press_any_button
#define STR_TOTAL_CREDIT     k_gtmain_str_total_credit
#define STR_POLE_POSITION    k_gtmain_str_pole_position
#endif
extern char *g_gtmain_prize_rank_ptrs[];
int menu_pulse_color(int level);
void font_set_mode(int mode);

int prize_result_draw(int ot, int x, int y, int unused, int brightness)
{
    struct ResultState *r;
    int mode;
    int lang;
    int credit_color;
    int place_color;
    int t;
    char *s;
    int w;
    int cx;

    font_set_mode(0);
    r = (struct ResultState *)g_gtmain_menu_work_area;
    mode = r->mode;
    lang = r->lang;
    credit_color = credit_amount_colors[lang];
    place_color = 3;
    if (mode < 3) {
        if (mode >= 0) {
            place_color = k_gtmain_podium_rank_color_table[mode][lang];
        }
    }
    t = r->phase - 66;
    if (t >= 0) {
        draw_credit_amount(ot, x, y, credit_color, brightness, r->before, r->before_width, 92, t);
    }
    t = r->phase - 90;
    if (t >= 0) {
        draw_credit_amount(ot, x, y, credit_color, brightness, r->after - r->before, r->width, 158, t);
    }
    t = r->phase - 54;
    if (t >= 0) {
        s = g_gtmain_prize_rank_ptrs[r->mode];
        if ((*(int *)r & 0xffff00) == 0) {
            s = STR_POLE_POSITION;
        }
        cx = 160;
        w = font_string_width(3, s);
        draw_text_slide_in(ot, x - ((w >> 1) - cx), y + 64, s, place_color, brightness, t);
    }
    font_set_face(RACE_FONT_12);
    t = r->phase - 78;
    if (t >= 0) {
        s = STR_TOTAL_CREDIT;
        cx = 160;
        w = font_string_width(2, s);
        draw_text_slide_in(ot, x - ((w >> 1) - cx), y + 136, s, 3, brightness, t);
    }
    if (r->phase >= 170) {
        font_set_tint(menu_pulse_color(brightness >> 1));
        cx = 160;
        w = font_string_width(2, STR_PRESS_ANY_BUTTON);
        font_print_string(ot, x - ((w >> 1) - cx), y + 204, (int)STR_PRESS_ANY_BUTTON);
    }
    return 0;
}

enum {
    CHAMP_PHASE_LINE1 = 30,
    CHAMP_PHASE_LINE2 = 42,
    CHAMP_PHASE_HOLD = 60,
    CHAMP_PHASE_READY = 90
};
extern struct GTScreenDescriptor g_gtmain_prize_credit_screen;
#if defined(VERSION_US) || defined(VERSION_EU)
#else
extern char k_gtmain_str_bonus_credit[];
extern char g_gtmain_championship_bonus_str[];
#endif

#define RESULT (*(struct ResultState *)g_gtmain_menu_work_area)

int prize_result_init(void)
{
    int local[8];
    int sound;
    int w;
    struct GTScreenDescriptor *menu;
    char *text;

    __asm__("" : "=r"(menu) : "0"(&g_gtmain_prize_credit_screen));

    RESULT.phase = 0;
#if defined(VERSION_US) || defined(VERSION_EU)
    text = g_gtmain_loc_string_block + 0x9e9;
    menu->title = text;
#else
    menu->title = k_gtmain_str_bonus_credit;
#endif
    if (RESULT.mode == 0) {
        sound = 20;
    } else {
        sound = 21;
    }
    if (RESULT.flags & 1) {
#if defined(VERSION_US) || defined(VERSION_EU)
        menu->title = text + 80;
#else
        menu->title = g_gtmain_championship_bonus_str;
#endif
        sound = 19;
    }
    menu_bgm_play(sound);
    format_credit_amount(RESULT.before, local);
    RESULT.before_width = fixed_number_text_width(RACE_FONT_24, local);
    format_credit_amount(RESULT.after, local);
    RESULT.width = fixed_number_text_width(RACE_FONT_24, local);
    RESULT.gain = RESULT.after - RESULT.before;
    format_credit_amount(RESULT.gain, local);
    text = (char *)local;
    w = fixed_number_text_width(RACE_FONT_24, text);
    if (RESULT.width < w) {
        RESULT.width = w;
    }
    RESULT.rate = 1;
    RESULT.frames = 0;
    return 0;
}


struct RecordState {
    unsigned char flags;
    char after_flags_padding[27];
    char name[12];
    short phase;
    short after_phase_padding;
    char text[24];
    unsigned short tick;
};
#define RECORD (*(struct RecordState *)g_gtmain_menu_work_area)

int series_champion_update(void)
{
    struct PadInput *pad = (struct PadInput *)g_gtmain_menu_runner_ptr;
    struct RecordState *record;
    int result = 0;
    char *text;

    menu_bgm_poll();
    record = &RECORD;
    spin_object_update((struct SpinObjUpdate *)record->text, 1);
    if (pad->valid) {
        switch (RECORD.phase) {
        case CHAMP_PHASE_READY:
            if (pad->pressed & 0xff0f) {
                if (record->flags & 2) {
                    machine_get_setup((MachineGetState *)record->name, 0, &g_gtmain_menu_exit_screen_desc, 17, 0);
                    text = (char *)&machine_get_screen;
                } else {
                    text = (char *)&g_gtmain_menu_exit_screen_desc;
                }
                result = 3;
                menu_stack_push((struct GTScreenDescriptor *)text);
                menu_play_sfx(4);
            }
            break;
        case CHAMP_PHASE_LINE1:
        case CHAMP_PHASE_LINE2:
            menu_play_sfx(1);
        case CHAMP_PHASE_HOLD:
        default:
            record->phase++;
            break;
        }
    }
    record->tick = (record->tick + 1) & 3;
    return result;
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
#endif
extern char k_gtmain_podium_rank_color_table[][4];
extern char g_gtmain_car_staging_buf_0[];
void draw_gradient_rect(int ot, int x, int y, int w, int h, int bright, unsigned char r0, unsigned char g0, unsigned char b0, unsigned char r1, unsigned char g1, unsigned char b1);
void spin_object_draw(struct Obj *obj, int ot, int x, int y, int a4, int a5, int a6, unsigned short a7, int a8, unsigned short a9, int a10, int a11, int a12);

struct ChampState {
    unsigned char flags;
    char after_flags_padding[39];
    short phase;
    short after_phase_padding;
    char text[24];
    short lang;
};
#define CHAMP (*(struct ChampState *)g_gtmain_menu_work_area)
#if defined(VERSION_US) || defined(VERSION_EU)
#define LINE1 (g_gtmain_loc_string_block + 0x88c)
#define LINE2 (g_gtmain_loc_string_block + 0x89a)
#define PRESS (g_gtmain_loc_string_block + 0x90c)
#else
#define LINE1 line1
#define LINE2 line2
#define PRESS k_gtmain_str_press_any_button
#endif

int series_champion_draw(int ot, int x, int y, int fb_y, int brightness)
{
    struct ChampState *champ = &CHAMP;
    int color;
#if !defined(VERSION_US) && !defined(VERSION_EU)
    char line1[] = "You Are The";
    char line2[] = "Series Champion!";
#endif
    int t;
    int cx;
    int w;

    font_set_face(RACE_FONT_24);
    font_set_mode(2);
    t = champ->phase - 30;
    color = k_gtmain_podium_rank_color_table[0][champ->lang];
    if (t >= 0) {
        cx = 160;
        w = font_string_width(3, LINE1);
        draw_text_slide_in(ot, x - ((w >> 1) - cx), y + 112, LINE1, color, brightness, t);
    }
    t = champ->phase - 42;
    if (t >= 0) {
        cx = 160;
        w = font_string_width(3, LINE2);
        draw_text_slide_in(ot, x - ((w >> 1) - cx), y + 136, LINE2, color, brightness, t);
    }
    if (champ->phase >= 90) {
        font_set_face(RACE_FONT_12);
        font_set_tint(menu_pulse_color(brightness >> 1));
        cx = 160;
        w = font_string_width(2, PRESS);
        font_print_string(ot, x - ((w >> 1) - cx), y + 204, PRESS);
    }
    spin_object_draw(champ->text, ot, x + 160, y + 106, 90000, g_gtmain_car_staging_buf_0, 8, 36, 8, 101, 540, 192, 96);
    draw_gradient_rect(ot + 16000, x, y, 320, 240, brightness, 0, 64, 128, 64, 32, 32);
    return 0;
}

typedef struct {
    SVECTOR rot;
    VECTOR trans;
    short timer;
    short pad;
} AnimState;

typedef struct {
    char lead_padding[0x28];
    short phase;
    short pad2a;
    AnimState anim;
} ChampionScreenWork;

struct SpinObject;
void pad_info_act_gtos_alias(struct SpinObject *obj);

int series_champion_init(void)
{
    ChampionScreenWork *w = (ChampionScreenWork *)g_gtmain_menu_work_area;

    w->phase = 0;
    pad_info_act_gtos_alias(&w->anim);
    w->anim.rot.vx += 0;
    w->anim.rot.vz += 0x80;
    return 0;
}

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_congratulations[];
int prize_result_update();
int prize_result_draw(int, int, int, int, int);
int prize_result_init(void);
int series_champion_update(void);
int series_champion_draw(int, int, int, int, int);
int series_champion_init(void);
int menu_screen_noop(void);

struct GTScreenDescriptor g_gtmain_prize_credit_screen = {
    0x200, g_gtmain_loc_string_block + 0x9e9, prize_result_update, prize_result_draw, prize_result_init, menu_screen_noop, 18,
};
struct GTScreenDescriptor g_gtmain_championship_congrats_screen = {
    0x200, g_gtmain_str_congratulations, series_champion_update, series_champion_draw, series_champion_init, menu_screen_noop, 23,
};
#else

struct GTScreenDescriptor g_gtmain_prize_credit_screen = {
    0x200, k_gtmain_str_bonus_credit, prize_result_update, prize_result_draw, prize_result_init, menu_screen_noop, 18,
};
#endif
extern struct GTScreenDescriptor g_gtmain_menu_root_screen_desc;
extern int g_gtmain_prize_tim_frame_count;
void *archive_read_header(char *path, int *out_lba, void *buf, unsigned int size);
int archive_read_entry();
void xa_init_stream_sector(void);
void cd_set_drive_mode(u_char mode);
void xa_stop(int wait);

typedef struct {
    unsigned char flags;
    char kind;
    char index;
    int amount;
    int total;
} PrizeResult;

#ifdef VERSION_EU
int race_menu_run_loop_eu();
#else
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
void xa_init_stream_sector();
#else
#endif

void prize_result_menu(int prize_kind, int finish_place, int credit_amount, int total_credits, int prize_flags)
{
    PrizeResult *state;
    char *buffer;
    int v3;
    int v4;
    int v5;
    int v6;
    int archive_lba[4];
    int v8;
    int v9;
    int v10;
    int v11;

    printf("prize result menu\n");
    state = (PrizeResult *)g_gtmain_menu_work_area;
    buffer = g_gtmain_menu_work_area + 0x4000;
    if ((prize_kind == 0) & (credit_amount == 0))
        return;
    if ((prize_flags & 1) != 0) {
        cd_set_drive_mode(0x80);
        v3 = (int)"arcade2.file";
        v4 = crt_getenv(v3);
        v5 = archive_read_header(v4, (int)&archive_lba, (int)state, 0x1000);
        v6 = crt_getenv(v3);
        archive_read_entry(v6, v5, archive_lba[0], 6, (int)g_gtmain_car_staging_buf_0, 0);
        v8 = 0;
        v9 = crt_getenv(v3);
        archive_read_entry(v9, v5, archive_lba[0], 7, (int)buffer, 0);
        car_upload_texture(buffer, 8);
        v10 = *(short *)&g_gtmain_prize_tim_frame_count;
        v11 = 0;
        if (v10 > 0) {
            do {
                car_upload_clut(buffer, v8 << 6 | 0x24, v11);
                ++v11;
                v8 += 4;
            } while (v11 < v10);
        }
        relocate_prize_model_set(g_gtmain_car_staging_buf_0, 8);
    }
    state->flags = prize_flags;
    state->kind = prize_kind;
    state->index = finish_place;
    state->amount = credit_amount;
    state->total = total_credits;
    race_menu_set_initial_screen((int)&g_gtmain_prize_credit_screen);
    race_menu_set_root((struct MenuContext *)g_gtmain_menu_root_ctx, &g_gtmain_menu_root_screen_desc);
#if defined(VERSION_US) || defined(VERSION_EU)
    xa_init_stream_sector();
#else
    xa_init_stream_sector();
#endif
    xa_stop(1);
#ifdef VERSION_EU
    race_menu_run_loop_eu();
#else
    race_menu_run_loop();
#endif
    xa_stop(1);
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtmain_str_congratulation[];
struct GTScreenDescriptor g_gtmain_championship_congrats_screen = {
    0x200, k_gtmain_str_congratulation, series_champion_update, series_champion_draw, series_champion_init, menu_screen_noop, 23,
};
#endif

#include "arcade_entry_unlocked.inc"

#include "arcade_unlock.h"
#include "gtmain_internal.h"

static int count_unlocked_bonus_tracks(void)
{
    int count;
    int v2;

    count = 0;
    v2 = 0;
    do {
        count = count + arcade_entry_unlocked(v2 + 8);
        ++v2;
    } while ((unsigned char)(v2 < 4) != 0);
    return count;
}

int all_arcade_tracks_cleared_normal(void)
{
    int track;
    int v2;
    int v3;
    int v4;
    int v5;

    track = 0;
    v2 = (int)g_gtmain_arcade_progress_records;
    do {
        v3 = v2 + 0x8fc;
        v4 = v2 + 0x8ff;
        do {
            if ((unsigned char)((unsigned int)*(unsigned char *)v3 < 2) == 0) {
                ++v3;
            } else {
                v5 = 0;
                return v5;
            }
        } while ((unsigned char)(v3 < v4) != 0);
        ++track;
        v2 += 4;
    } while ((unsigned char)(track < 8) != 0);
    v5 = 1;
    return v5;
}

int all_arcade_tracks_cleared_hard(void)
{
    int track;
    int v2;
    int v3;
    int v4;
    int v5;

    track = 0;
    v2 = (int)g_gtmain_arcade_progress_records;
    do {
        v3 = v2 + 0x8fc;
        v4 = v2 + 0x8ff;
        do {
            if ((unsigned char)((unsigned int)*(unsigned char *)v3 < 4) == 0) {
                ++v3;
            } else {
                v5 = 0;
                return v5;
            }
        } while ((unsigned char)(v3 < v4) != 0);
        ++track;
        v2 += 4;
    } while ((unsigned char)(track < 8) != 0);
    v5 = 1;
    return v5;
}

int menu_call_callback(int (*fn)(void))
{
    return fn();
}
