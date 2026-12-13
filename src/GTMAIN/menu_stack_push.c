#include <strings.h>
#include "gtmain_internal.h"
#include "menu_context.h"
#include "player_pad.h"

/* Course basenames used by the result panels, in original .rdata order. */

const char result_course_circuit[8] = "circuit";
const char result_course_highway[8] = "highway";
const char result_course_test_in2[12] = "test_in2";
const char result_course_autumn[8] = "autumn";
const char result_course_shortway[12] = "shortway";
const char result_course_short[8] = "short";
const char result_course_mountain[12] = "mountain";
const char result_course_testline[12] = "testline";
const char result_course_hifi_outbahn[16] = "hifi_outbahn";
const char result_course_hifi_highway[16] = "hifi_highway";
const char result_course_hifi_shortway[16] = "hifi_shortway";

char *strip_arcade_course_prefix(char *name)
{
    if (strncmp(name, "ARCADE ", 7) == 0) {
        name += 7;
    }
    return name;
}
#if defined(VERSION_US) || defined(VERSION_EU)

#endif

/* Menu runner: puts a screen on top of the stack; -1 when the stack is full. */

int menu_stack_push(struct GTScreenDescriptor *screen)
{
    struct MenuContext *menu;

    menu = (struct MenuContext *)g_gtmain_menu_runner_ptr;
    if (menu->depth >= 15) {
        return -1;
    }
    menu->depth++;
    menu->screens[menu->depth] = screen;
    return 0;
}

/* Menu runner: drops the top screen; -1 when only the bottom one is left. */

int menu_stack_pop(void)
{
    struct MenuContext *menu;
    int result;

    menu = (struct MenuContext *)g_gtmain_menu_runner_ptr;
    if (menu->depth > 0) {
        menu->depth--;
        result = 0;
    } else {
        result = -1;
    }
    return result;
}

/* Menu runner: puts a screen in place of the top one. */

void menu_stack_replace(struct GTScreenDescriptor *screen)
{
    struct MenuContext *menu;

    menu = (struct MenuContext *)g_gtmain_menu_runner_ptr;
    menu->screens[menu->depth] = screen;
}

/* Menu runner: stores a mode (its callers pass 0, 1, 2 or 4) in the running menu. */

void menu_set_fade_speed(int value)
{
    ((struct MenuContext *)g_gtmain_menu_runner_ptr)->footer_mode = value;
}

/* Ranking screen course-name lists, and the menu colours: a palette entry packed as 0xBBGGRR, scaled by level out of 255. */
extern const char result_course_testline[], result_course_mountain[], result_course_short[];
extern const char result_course_shortway[], result_course_autumn[], result_course_test_in2[];
extern const char result_course_highway[], result_course_circuit[];
extern const char result_course_hifi_shortway[], result_course_hifi_highway[], result_course_hifi_outbahn[];
static const char *result_courses[] = {
    result_course_testline, result_course_mountain, result_course_short, result_course_shortway,
    result_course_autumn, result_course_test_in2, result_course_highway, result_course_circuit, 0,
};
static const char *result_hifi_courses[] = {
    result_course_hifi_shortway, result_course_hifi_highway, result_course_hifi_outbahn, 0,
};
asm("\t.globl k_gtmain_ranking_course_names\nk_gtmain_ranking_course_names = result_courses\n"
    "\t.globl k_gtmain_ranking_hifi_course_names\nk_gtmain_ranking_hifi_course_names = result_hifi_courses\n");

static struct {
    unsigned char rgb[26][3];
    unsigned char padding[2];
} k_gtmain_ui_color_palette_rgb = {
    {
        { 209,  79,   0 }, {  45,  45,  45 }, { 209, 209,   0 }, { 255, 255, 255 },
        { 255,   0,   0 }, {  40,  76, 220 }, { 166, 228, 244 }, { 154, 121, 184 },
        {  45,  45,  45 }, { 209,  79,   0 }, {  60,  56, 200 }, {  40,  76, 220 },
        {   0, 132, 140 }, { 181,  25,  25 }, { 255, 148,   0 }, {  82,  82, 156 },
        {  99,  99,  99 }, {  49,  49,  49 }, {  44,  22, 170 }, { 216, 207,  50 },
        { 172, 195, 226 }, { 181, 104,  85 }, { 189, 169,  50 }, {  50, 190, 130 },
        {  90, 190,  50 }, {   0,   0,   0 },
    }
};
int menu_palette_color(int index, int level)
{
    unsigned char *rgb = k_gtmain_ui_color_palette_rgb.rgb[index];

    return ((level * rgb[0] / 255) & 0xff) | (((level * rgb[1] / 255) & 0xff) << 8) | (((level * rgb[2] / 255) & 0xff) << 16);
}

int menu_gray_color(int level)
{
    int c;

    c = level & 0xff;
    return c | c << 8 | c << 0x10;
}

/* Menu alert pulse: scales the current white/red pulse step by a brightness into a packed 0xBBGGRR colour. */

unsigned char k_gtmain_alert_pulse_rgb[16][3] = {
    { 255, 255, 255 }, { 255, 255, 255 }, { 255, 0, 0 }, { 255, 0, 0 },
    { 255, 255, 255 }, { 255, 255, 255 }, { 255, 0, 0 }, { 255, 0, 0 },
    { 255, 255, 255 }, { 255, 255, 255 }, { 255, 0, 0 }, { 255, 0, 0 },
    { 255, 255, 255 }, { 255, 255, 255 }, { 255, 0, 0 }, { 255, 0, 0 },
};

int menu_flash_color(int scale)
{
    unsigned char *rgb;

    rgb = k_gtmain_alert_pulse_rgb[*pulse_phase];
    return (scale * rgb[0] / 255 & 0xff) | (scale * rgb[1] / 255 & 0xff) << 8 | (scale * rgb[2] / 255 & 0xff) << 16;
}

/* The menus' pulsing grey: pulse_phase's colour in the gray pulse table,
 * scaled by level / 255, as 0xBBGGRR. */

#if defined(VERSION_US) || defined(VERSION_EU)
unsigned char k_gtmain_gray_pulse_rgb[16][3] = {
    { 255, 255, 255 }, { 245, 245, 245 }, { 238, 238, 238 }, { 220, 220, 220 },
    { 212, 212, 212 }, { 204, 204, 204 }, { 196, 196, 196 }, { 188, 188, 188 },
    { 180, 180, 180 }, { 172, 172, 172 }, { 154, 154, 154 }, { 140, 140, 140 },
    { 154, 154, 154 }, { 180, 180, 180 }, { 204, 204, 204 }, { 224, 224, 224 },
};
char k_gtmain_podium_rank_color_table[4][4] = {
    { 2, 2, 3, 3 }, { 6, 6, 3, 3 }, { 0, 4, 0, 4 }, { 6, 6, 6, 6 },
};
#else
unsigned char k_gtmain_gray_pulse_rgb[16][3] = {
    { 255, 255, 255 }, { 255, 255, 255 }, { 238, 238, 238 }, { 220, 220, 220 },
    { 202, 202, 202 }, { 184, 184, 184 }, { 166, 166, 166 }, { 148, 148, 148 },
    { 130, 130, 130 }, { 112, 112, 112 }, {  94,  94,  94 }, {  70,  70,  70 },
    { 116, 116, 116 }, { 162, 162, 162 }, { 192, 192, 192 }, { 224, 224, 224 },
};
#endif

int menu_pulse_color(int level)
{
    unsigned char *rgb;

    rgb = k_gtmain_gray_pulse_rgb[*pulse_phase];
    return (level * rgb[0] / 0xff & 0xff) | (level * rgb[1] / 0xff & 0xff) << 8 | (level * rgb[2] / 0xff & 0xff) << 16;
}

int menu_pulse_channel(int channel, int scale)
{
    int idx;

    idx = *pulse_phase;
    switch (channel) {
    case PULSE_CH_R:
        return scale * k_gtmain_gray_pulse_rgb[idx][0] / 255;
    case PULSE_CH_G:
        return scale * k_gtmain_gray_pulse_rgb[idx][1] / 255;
    case PULSE_CH_B:
    default:
        return scale * k_gtmain_gray_pulse_rgb[idx][2] / 255;
    }
}

int menu_step_cursor(unsigned short buttons, int value, int count, int dec_mask, int inc_mask, int sound, int wrap)
{
    if (buttons & dec_mask) {
        if (sound >= 0) {
            menu_play_sfx(sound);
        }
        value--;
        if (value < 0) {
            if (wrap != 0) {
                value = count - 1;
            } else {
                value = 0;
            }
        }
    }
    if (buttons & inc_mask) {
        if (sound >= 0) {
            menu_play_sfx(sound);
        }
        value++;
        if (value >= count) {
            if (wrap != 0) {
                value = 0;
            } else {
                value = count - 1;
            }
        }
    }
    return value;
}

#if defined(VERSION_US) || defined(VERSION_EU)
void play_sfx_pan(int, int, int, int);
#else
#endif

void menu_play_sfx(int sfx_id)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    play_sfx_pan(sfx_id, 0x4000, 0x40, 0);
#else
    play_sfx_pan(sfx_id, 0x4000, 0x40, 0);
#endif
}

/* Menu runner: reads both pads into the running menu's pad states. */

void player_pad_update(PadState *pad, unsigned char *buf);

int menu_poll_pads(void)
{
    struct MenuContext *menu;
    unsigned char *raw;

    menu = (struct MenuContext *)g_gtmain_menu_runner_ptr;
    pad_update();
    raw = pad_raw_buffer(0);
    player_pad_update(&menu->pad[0], raw);
    menu->pad_raw[0] = pad_raw_buffer(0);
    raw = pad_raw_buffer(4);
    player_pad_update(&menu->pad[1], raw);
    menu->pad_raw[1] = pad_raw_buffer(4);
    return 1;
}

struct MenuCtx;
void menu_draw_screen(struct MenuCtx *, int, int, int);

void menu_system_draw(void)
{
    struct MenuContext *menu;

    menu = (struct MenuContext *)g_gtmain_menu_runner_ptr;
    if (kanji_enabled != 0) {
        kanji_cache_init();
    }
    switch (menu->slide) {
    case MENU_SCREEN_SLIDE_NONE:
        menu_draw_screen((struct MenuCtx *)g_gtmain_menu_runner_ptr, 0, 0, 0);
        break;
    case MENU_SCREEN_SLIDE_DOWN: {
        struct MenuCtx **ctx_ptr = (struct MenuCtx **)&g_gtmain_menu_runner_ptr;
        menu_draw_screen(*ctx_ptr, 0, -menu->slide_y, 0);
        menu_draw_screen(*ctx_ptr, 0, menu->height - menu->slide_y, 1);
        break;
    }
    case MENU_SCREEN_SLIDE_UP: {
        struct MenuCtx **ctx_ptr = (struct MenuCtx **)&g_gtmain_menu_runner_ptr;
        menu_draw_screen(*ctx_ptr, 0, menu->slide_y - menu->height, 1);
        menu_draw_screen(*ctx_ptr, 0, menu->slide_y, 0);
        break;
    }
    case MENU_SCREEN_SLIDE_RIGHT: {
        struct MenuCtx **ctx_ptr = (struct MenuCtx **)&g_gtmain_menu_runner_ptr;
        menu_draw_screen(*ctx_ptr, -menu->slide_x, 0, 0);
        menu_draw_screen(*ctx_ptr, menu->width - menu->slide_x, 0, 1);
        break;
    }
    case MENU_SCREEN_SLIDE_LEFT: {
        struct MenuCtx **ctx_ptr = (struct MenuCtx **)&g_gtmain_menu_runner_ptr;
        menu_draw_screen(*ctx_ptr, menu->slide_x - menu->width, 0, 1);
        menu_draw_screen(*ctx_ptr, menu->slide_x, 0, 0);
        break;
    }
    }
}

/* Menu runner: the frame loop's done test; 2 once the running menu is exiting, else 0. */

int menu_system_done(void)
{
    struct MenuContext *menu;
    int exiting;

    menu = (struct MenuContext *)g_gtmain_menu_runner_ptr;
    if ((unsigned int)menu->pad == 0) {
        exiting = 0;
    } else {
        exiting = (menu->exiting != 0) << 1;
    }
    return exiting;
}

#include "menu_slide_start.inc"

#include "menu_context.h"

/* Steps the menu runner's slide: phases 1-2 slide one offset down and 3-4 the
 * other, each by its own speed, until it passes zero. */
#include "gtmain_internal.h"

void menu_step_slide_transition(void)
{
    struct MenuContext *runner = (struct MenuContext *)g_gtmain_menu_runner_ptr;
    int phase = runner->slide;
    if (phase <= MENU_SCREEN_SLIDE_NONE) {
        return;
    }
    if (phase < MENU_SCREEN_SLIDE_DOWN) {
        runner->slide_x -= runner->step_x;
        if (runner->slide_x < 0) {
            runner->slide = MENU_SCREEN_SLIDE_NONE;
        }
    } else if (phase <= MENU_SCREEN_SLIDE_UP) {
        runner->slide_y -= runner->step_y;
        if (runner->slide_y < 0) {
            runner->slide = MENU_SCREEN_SLIDE_NONE;
        }
    }
}

const char menu_escape_debug[20] = "menu escape com.\n";
