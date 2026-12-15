#include "gt_config.h"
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

#define MENU_STRIP_PREFIX strip_arcade_course_prefix
#define MENU_ACTIVE ((struct MenuContext *)g_gtmain_menu_runner_ptr)
#define MENU_POP menu_stack_pop
#define MENU_REPLACE void menu_stack_replace
#include "menu_stack.inc"
#undef MENU_STRIP_PREFIX
#undef MENU_ACTIVE
#undef MENU_POP
#undef MENU_REPLACE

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

#include "menu_palette.inc"

/* Menu alert pulse: scales the current white/red pulse step by a brightness into a packed 0xBBGGRR colour. */

unsigned char k_gtmain_alert_pulse_rgb[16][3] = {
#include "menu_alert_colors.inc"
};

#define MENU_PULSE_PHASE (*pulse_phase)
#define MENU_PULSE_TABLE k_gtmain_alert_pulse_rgb
int menu_flash_color(int scale)
{
#include "menu_pulse_rgb.inc"
}
#undef MENU_PULSE_TABLE

/* The menus' pulsing grey: pulse_phase's colour in the gray pulse table,
 * scaled by level / 255, as 0xBBGGRR. */

unsigned char k_gtmain_gray_pulse_rgb[16][3] = {
#include "menu_cursor_colors.inc"
};
#if GT_LOCALE_WEST
char k_gtmain_podium_rank_color_table[4][4] = {
    { 2, 2, 3, 3 }, { 6, 6, 3, 3 }, { 0, 4, 0, 4 }, { 6, 6, 6, 6 },
};
#endif

#define MENU_PULSE_TABLE k_gtmain_gray_pulse_rgb
int menu_pulse_color(int scale)
{
#include "menu_pulse_rgb.inc"
}

#include "menu_pulse_channel.inc"
#undef MENU_PULSE_TABLE
#undef MENU_PULSE_PHASE

int menu_step_cursor(unsigned short buttons, int value, int count, int dec_mask, int inc_mask, int sound, int wrap)
{
#include "menu_step_cursor.inc"
}

void menu_play_sfx(int sfx_id)
{
    play_sfx_pan(sfx_id, 0x4000, 0x40, 0);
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
    player_pad_update(&menu->controllers[0], raw);
    menu->pad_raw[0] = pad_raw_buffer(0);
    raw = pad_raw_buffer(4);
    player_pad_update(&menu->controllers[1], raw);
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
    if ((unsigned int)menu->controllers == 0) {
        exiting = 0;
    } else {
        exiting = (menu->exiting != 0) << 1;
    }
    return exiting;
}

#include "menu_slide_start.inc"

/* Steps the menu runner's slide: phases 1-2 slide one offset down and 3-4 the
 * other, each by its own speed, until it passes zero. */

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
