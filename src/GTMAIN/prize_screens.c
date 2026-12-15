#include "gt_config.h"
#include "gt_race_manifests.h"
#include <sys/types.h>
#include <libgte.h>
#include <stdio.h>
#include "gt_crt.h"
#include "gt_screen_descriptor.h"
#include "machine_get.h"
#include "car_preview_pose.h"
#include "archive_io.h"
#include "race_font.h"
#include "race_menu_root.h"
#include "gtmain_internal.h"

#if GT_LOCALE_JP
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
void font_set_tint(unsigned int rgb);

#if GT_LOCALE_WEST
extern char g_gtmain_str_ordinal_1st_base[];
char *g_gtmain_prize_rank_ptrs[7] = {
    g_gtmain_str_ordinal_1st_base, g_gtmain_str_ordinal_1st_base + 4, g_gtmain_str_ordinal_1st_base + 8, g_gtmain_str_ordinal_1st_base + 12,
    g_gtmain_str_ordinal_1st_base + 16, g_gtmain_str_ordinal_1st_base + 20, g_gtmain_str_ordinal_1st_base + 24,
};
char credit_amount_colors[4] = { 2, 3, 2, 2 };

#else
char credit_amount_colors[4] = {
    0,
    0,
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
    cnt = PRIZE_CREDIT_INIT_COUNT;
    neg = 0;
    if (n < 0) {
        n = -n;
        neg = 1;
    }
#define FORMAT_CREDIT_DIGITS() \
    { \
        q = n / 10; \
        for (i = 0; i < 16; i++) { \
            buf[len++] = n + '0' - q * 10; \
            n /= 10; \
            q = n / 10; \
            if (n == 0) \
                break; \
            if (++cnt >= 3) { \
                cnt = 0; \
                buf[len++] = ','; \
            } \
        } \
        if (neg) \
            *s++ = '-'; \
        for (i = len - 1; i >= 0; i--) \
            *s++ = buf[i]; \
    }

#if GT_LOCALE_WEST
    if (n == 0) {
        *s++ = '0';
    } else {
        FORMAT_CREDIT_DIGITS();
    }
#else
    if (n != 0) {
        FORMAT_CREDIT_DIGITS();
        *s++ = '0';
    }
    *s++ = '0';
#endif
#undef FORMAT_CREDIT_DIGITS
    *s = 0;
}

extern struct GTScreenDescriptor g_gtmain_championship_congrats_screen;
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
                menu_play_sfx(PRIZE_SFX_COUNT_DONE);
            } else {
                menu_play_sfx((MENU.lang & 1) + PRIZE_SFX_COUNT);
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
            menu_play_sfx(MENU_SFX_SLIDE);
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
                menu_play_sfx(MENU_SFX_SELECT);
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

#if GT_LOCALE_JP
extern char k_gtmain_str_credit_unit[];
#endif
void font_set_face(int font);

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
#if GT_LOCALE_WEST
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

#if GT_LOCALE_WEST
extern char g_gtmain_str_total_credits[];
extern char g_gtmain_str_pole_position[];
#define STR_PRESS_ANY_BUTTON g_gtmain_str_press_any_button
#define STR_TOTAL_CREDIT     g_gtmain_str_total_credits
#define STR_POLE_POSITION    g_gtmain_str_pole_position
#else
extern char k_gtmain_str_total_credit[];
extern char k_gtmain_str_pole_position[];
#define STR_PRESS_ANY_BUTTON k_gtmain_str_press_any_button
#define STR_TOTAL_CREDIT     k_gtmain_str_total_credit
#define STR_POLE_POSITION    k_gtmain_str_pole_position
#endif
extern char *g_gtmain_prize_rank_ptrs[];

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
#if GT_LOCALE_WEST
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

    /* kept: stops GCC 2.7.2 CSE from folding &g_gtmain_prize_credit_screen into direct offsets. */
    __asm__("" : "=r"(menu) : "0"(&g_gtmain_prize_credit_screen));

    RESULT.phase = 0;
#if GT_LOCALE_WEST
    text = g_gtmain_loc_string_block + 0x9e9;
    /* Original: menu is initialized by the __asm__ barrier above (stripped on LP64). */
    menu->title = text;
#else
    /* Original: menu is initialized by the __asm__ barrier above (stripped on LP64). */
    menu->title = k_gtmain_str_bonus_credit;
#endif
    if (RESULT.mode == 0) {
        sound = 20;
    } else {
        sound = 21;
    }
    if (RESULT.flags & 1) {
#if GT_LOCALE_WEST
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
    char pad_0[27];
    char name[12];
    short phase;
    unsigned char pad_2[2];
    struct CarPreviewPose pose;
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
    spin_object_update(&record->pose, 1);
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
                menu_play_sfx(MENU_SFX_SELECT);
            }
            break;
        case CHAMP_PHASE_LINE1:
            /* fallthrough */
        case CHAMP_PHASE_LINE2:
            menu_play_sfx(MENU_SFX_SLIDE);
            /* fallthrough */
        case CHAMP_PHASE_HOLD:
        default:
            record->phase++;
            break;
        }
    }
    record->tick = (record->tick + 1) & 3;
    return result;
}

void spin_object_draw(struct CarPreviewPose *obj, int ot, int x, int y, int a4, int a5, int a6, unsigned short a7, int a8, unsigned short a9, int a10, int a11, int a12);

struct ChampState {
    unsigned char flags;
    char pad_1[39];
    short phase;
    unsigned char pad_3[2];
    struct CarPreviewPose pose;
    short lang;
};
#define CHAMP (*(struct ChampState *)g_gtmain_menu_work_area)
#if GT_LOCALE_WEST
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
#if GT_LOCALE_JP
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
    spin_object_draw(&champ->pose, ot, x + 160, y + 106, 90000, g_gtmain_car_staging_buf_0, 8, 36, 8, 101, 540, 192, 96);
    draw_gradient_rect(ot + 16000, x, y, 320, 240, brightness, 0, 64, 128, 64, 32, 32);
    return 0;
}

int series_champion_init(void)
{
    struct ChampState *w = &CHAMP;

    w->phase = 0;
    pad_info_act_gtos_alias(&w->pose);
    w->pose.rx += 0;
    w->pose.rz += 0x80;
    return 0;
}

#if GT_LOCALE_WEST
int prize_result_update(void);
int prize_result_draw(int, int, int, int, int);
int prize_result_init(void);
int series_champion_update(void);
int series_champion_draw(int, int, int, int, int);
int series_champion_init(void);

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
extern int g_gtmain_prize_tim_frame_count;
void cd_set_drive_mode(u_char mode);
void xa_stop(int wait);

typedef struct {
    unsigned char flags;
    char kind;
    char index;
    int amount;
    int total;
} PrizeResult;

void prize_result_menu(int prize_kind, int finish_place, int credit_amount, int total_credits, int prize_flags)
{
    PrizeResult *state;
    CarTexture *buffer;
    int archive_key;
    char *path;
    ArchiveHeader *header;
    char *model_path;
    int archive_lba[4];
    int clut_row;
    char *texture_path;
    int frame_count;
    int frame_idx;

    printf("prize result menu\n");
    state = (PrizeResult *)g_gtmain_menu_work_area;
    buffer = (CarTexture *)(g_gtmain_menu_work_area + 0x4000);
    if ((prize_kind == 0) & (credit_amount == 0))
        return;
    if ((prize_flags & 1) != 0) {
        cd_set_drive_mode(0x80);
        archive_key = (int)"arcade2.file";
        path = (char *)crt_getenv(archive_key);
        header = archive_read_header(path, archive_lba, state, 0x1000);
        model_path = (char *)crt_getenv(archive_key);
        archive_read_entry(model_path, header, archive_lba[0], 6, g_gtmain_car_staging_buf_0, 0);
        clut_row = 0;
        texture_path = (char *)crt_getenv(archive_key);
        archive_read_entry(texture_path, header, archive_lba[0], 7, buffer, 0);
        car_upload_texture(buffer, 8);
        frame_count = *(short *)&g_gtmain_prize_tim_frame_count;
        frame_idx = 0;
        if (frame_count > 0) {
            do {
                car_upload_clut(buffer, clut_row << 6 | 0x24, frame_idx);
                ++frame_idx;
                clut_row += 4;
            } while (frame_idx < frame_count);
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
    xa_init_stream_sector();
    xa_stop(1);
    race_menu_run_loop();
    xa_stop(1);
}

#if GT_LOCALE_JP
struct GTScreenDescriptor g_gtmain_championship_congrats_screen = {
    0x200, k_gtmain_str_congratulation, series_champion_update, series_champion_draw, series_champion_init, menu_screen_noop, 23,
};
#endif

#include "arcade_entry_unlocked.inc"

#include "arcade_unlock.h"

static int count_unlocked_bonus_tracks(void)
{
    int count;
    int idx;

    count = 0;
    idx = 0;
    do {
        count = count + arcade_entry_unlocked(idx + 8);
        ++idx;
    } while ((unsigned char)(idx < 4) != 0);
    return count;
}

int all_arcade_tracks_cleared_normal(void)
{
    int track;
    int rec_ptr;
    int flag_ptr;
    int flag_end;
    int cleared;

    track = 0;
    rec_ptr = (int)g_gtmain_arcade_progress_records;
    do {
        flag_ptr = rec_ptr + 0x8fc;
        flag_end = rec_ptr + 0x8ff;
        do {
            if ((unsigned char)((unsigned int)*(unsigned char *)flag_ptr < 2) == 0) {
                ++flag_ptr;
            } else {
                cleared = 0;
                return cleared;
            }
        } while ((unsigned char)(flag_ptr < flag_end) != 0);
        ++track;
        rec_ptr += 4;
    } while ((unsigned char)(track < 8) != 0);
    cleared = 1;
    return cleared;
}

int all_arcade_tracks_cleared_hard(void)
{
    int track;
    int rec_ptr;
    int flag_ptr;
    int flag_end;
    int cleared;

    track = 0;
    rec_ptr = (int)g_gtmain_arcade_progress_records;
    do {
        flag_ptr = rec_ptr + 0x8fc;
        flag_end = rec_ptr + 0x8ff;
        do {
            if ((unsigned char)((unsigned int)*(unsigned char *)flag_ptr < 4) == 0) {
                ++flag_ptr;
            } else {
                cleared = 0;
                return cleared;
            }
        } while ((unsigned char)(flag_ptr < flag_end) != 0);
        ++track;
        rec_ptr += 4;
    } while ((unsigned char)(track < 8) != 0);
    cleared = 1;
    return cleared;
}

int menu_call_callback(int (*fn)(void))
{
    return fn();
}
