#include <sys/types.h>
#include <stdio.h>
#include "machine_get.h"
#include "menu_input.h"
#include "gtmain_internal.h"
#include "keyboard_input.h"
#include "gt_crt.h"
#include "race_font.h"
/* The licence-acquired screen's state, kept in g_gtmain_quick_menu_state while it runs. */
struct LicenseAcquiredState {
    char lead_gap[6];
    char license;               /* row of license_acquired_titles: B, A, IA */
    char after_license_gap[2];
    char show_image;
    unsigned char flags;        /* bit 0: licence award screen next; bit 2: machine-get screen next */
    char before_timer_gap[29];
    unsigned short timer;
    char after_timer_gap[2];
    /* The next two are g_gtmain_title_anim_blink_parity and g_gtmain_title_anim_countdown,
       which step_title_animation steps each frame. */
    unsigned char title_anim_blink_parity;  /* column of license_acquired_title_palettes */
    char after_blink_parity_align;
    short title_anim_countdown;
    char before_spin_object_gap[12];
    char spin_object[22];
};

struct LicenseResultState {
    int title;
    union {
        signed char medal;
        unsigned char medal_u;
    } rank;
    signed char name_entry_slot;
    char after_slot_padding[3];
    char show_image;
    unsigned char flags;
    char before_timer_padding[27];
    unsigned short timer;
    char after_timer_padding[4];
    unsigned char title_anim_blink_parity;
    char after_blink_parity_align;
    short title_anim_countdown;
    char before_spin_object_padding[12];
    char spin_object[22];
};

struct GTScreenDescriptor;
extern struct GTScreenDescriptor g_gtmain_license_session_screen;
extern struct GTScreenDescriptor g_gtmain_license_award_screen;
extern struct GTScreenDescriptor g_gtmain_license_name_entry_screen;
extern char g_gtmain_quick_menu_state[];

asm("\t.extern\tg_gtmain_license_session_screen, 28\n\t.extern\tg_gtmain_license_name_entry_screen, 28\n\t.extern\tg_gtmain_license_award_screen, 28\n");

int license_result_update(void)
{
    struct InputState *pad = (struct InputState *)g_gtmain_menu_runner_ptr;
    struct LicenseResultState *state;
    int ret;
    char *next_screen;

    menu_bgm_poll();
    state = (struct LicenseResultState *)g_gtmain_quick_menu_state;
    spin_object_update(state->spin_object, 1);
    ret = 0;
    if (pad->active != 0) {
        step_title_animation();
        switch (state->timer) {
        case 30:
            menu_play_sfx_gtmain(1);
            state->title_anim_countdown = 8;
            state->timer += 1;
            break;
        case 60:
            state->timer += 1;
            break;
        case 90:
            if ((pad->pressed & 0xff0f) != 0) {
                next_screen = (char *)&g_gtmain_license_session_screen;
                if (state->name_entry_slot >= 0) {
                    next_screen = (char *)&g_gtmain_license_name_entry_screen;
                } else if (state->flags & 1) {
                    next_screen = (char *)&g_gtmain_license_award_screen;
                } else if (state->flags & 4) {
                    next_screen = (char *)&machine_get_screen;
                }
                menu_stack_push(next_screen);
                ret = 3;
                menu_play_sfx_gtmain(4);
            }
            break;
        default:
            state->timer += 1;
            break;
        }
    }
    return ret;
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtmain_str_press_any_button[];
#endif
extern char k_gtmain_license_result_medal_palettes[];
#if defined(VERSION_US)
extern char g_gtmain_str_press_any_button[];
#elif defined(VERSION_EU)
extern char g_gtmain_eu_str_press_any_button[];
#endif
void draw_license_header();
struct Obj;
void spin_object_draw(struct Obj *, int, int, int, int, int, int, unsigned short, int, unsigned short, int, int, int);
int font_set_face();
void font_set_mode();
int font_set_tint();
int font_string_width();
int font_print_string();

/* The license result screen's draw: its header, then the sliding test title, the
   press-any-button prompt and the spinning car. */
int license_result_draw(int ot, int x, int y, int state, int fade)
{
    int layer;
    int fade_level;
    unsigned short title_ticks;
    char *menu_state;
    int width;
    unsigned char medal;
    int medal_palette;
    int color;
    const char *prompt_text;
    int hide_spin_obj;
    int medal_rank;
    int clut_row;

    int center = 160;

    layer = ot;
    fade_level = fade;
    draw_license_header(ot, x, y, fade_level);
    menu_state = g_gtmain_quick_menu_state;
    title_ticks = ((struct LicenseResultState *)g_gtmain_quick_menu_state)->timer;
    if (title_ticks >= 31) {
        char *row;
        unsigned char column;

        font_set_face(RACE_FONT_24);
        font_set_mode(0);
        width = font_string_width(3, *(int *)menu_state);
        row = k_gtmain_license_result_medal_palettes;
        medal = ((volatile struct LicenseResultState *)g_gtmain_quick_menu_state)->rank.medal_u;
        column = ((struct LicenseResultState *)g_gtmain_quick_menu_state)->title_anim_blink_parity;
        medal_palette = (row + 2 * (medal & 3))[column];
        draw_sliding_title(layer, x - ((width >> 1) - center), y + 0x40, *(volatile int *)menu_state, medal_palette, fade_level);
    }
    if (((struct LicenseResultState *)g_gtmain_quick_menu_state)->timer >= 90) {
        font_set_face(RACE_FONT_12);
        color = menu_pulse_color(fade_level >> 1);
        font_set_tint(color);
#if defined(VERSION_US)
        prompt_text = g_gtmain_str_press_any_button;
#elif defined(VERSION_EU)
        prompt_text = g_gtmain_eu_str_press_any_button;
#else
        prompt_text = k_gtmain_str_press_any_button;
#endif
        font_print_string(layer, x - ((font_string_width(2, prompt_text) >> 1) - center), y + 0xcc, prompt_text);
    }
    hide_spin_obj = ((struct LicenseResultState *)g_gtmain_quick_menu_state)->show_image;
    if (hide_spin_obj == 0) {
        medal_rank = ((struct LicenseResultState *)g_gtmain_quick_menu_state)->rank.medal;
        if (medal_rank > 0) {
            clut_row = medal_rank << 6;
            spin_object_draw((int)(g_gtmain_quick_menu_state + 60), layer, x + 0xa0, y + 0x69, 0x8000, (int)g_gtmain_car_staging_buf_1, 8, (clut_row + 0x100 << 6 | 0x14) & 0xffff, 8, (clut_row + 0x101 << 6 | 0x15) & 0xffff, 0x2e4, 0xc0, 0x60);
        }
    }
    return 0;
}

/* Sets up the licence test result screen: resets its timer and image, starts its spinning object,
   and picks the title and menu track by the result kind. */

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtmain_str_get_gold_prize[];
extern char k_gtmain_str_get_silver_prize[];
extern char k_gtmain_str_get_bronze_prize[];
extern char k_gtmain_str_failed[];
#endif
void pad_info_act_gtos_alias();

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_loc_string_block[];
#endif

int license_result_init(void)
{
    int state;
    int kind;
    int track;

    state = (int)(char *)&g_gtmain_quick_menu_state;
    ((struct LicenseResultState *)g_gtmain_quick_menu_state)->timer = 0;
    ((struct LicenseResultState *)g_gtmain_quick_menu_state)->show_image = 0;
    pad_info_act_gtos_alias((int)((struct LicenseResultState *)g_gtmain_quick_menu_state)->spin_object);
    kind = ((struct LicenseResultState *)g_gtmain_quick_menu_state)->rank.medal;
    switch (kind) {
    case 1:
#if defined(VERSION_US) || defined(VERSION_EU)
        *(int *)state = (int)(g_gtmain_loc_string_block + 0x8e3);
        track = 0x13;
#else
        *(int *)state = (int)k_gtmain_str_get_bronze_prize;
        track = 0x15;
#endif
        break;
    case 2:
#if defined(VERSION_US) || defined(VERSION_EU)
        *(int *)state = (int)(g_gtmain_loc_string_block + 0x8c9);
        track = 0x13;
#else
        *(int *)state = (int)k_gtmain_str_get_silver_prize;
        track = 0x14;
#endif
        break;
    case 3:
#if defined(VERSION_US) || defined(VERSION_EU)
        *(int *)state = (int)(g_gtmain_loc_string_block + 0x8b1);
#else
        *(int *)state = (int)k_gtmain_str_get_gold_prize;
#endif
        track = 0x13;
        break;
    default:
#if defined(VERSION_US) || defined(VERSION_EU)
        *(int *)state = (int)(g_gtmain_loc_string_block + 0x8fe);
#else
        *(int *)state = (int)k_gtmain_str_failed;
#endif
        track = 0x10;
        break;
    }
    menu_bgm_play(track);
    return 0;
}

struct GTScreenDescriptor;

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_congratulations[];
#endif


asm("\t.extern\tg_gtmain_license_award_screen, 28\n");

struct LicenseData {
    char pad[5];
    char index;
    char group;
    char event;
    char before_flags_padding[2];
    unsigned char flags;
    char before_name_padding[3];
    char name[14];
};

int license_name_entry_update(void)
{
    char *option = (char *)g_gtmain_menu_runner_ptr;
    int result = 0;
    struct LicenseData *license;
    char *name;
    char *entry;
    char *message;
    unsigned char flags;

    menu_bgm_poll();
    license = (struct LicenseData *)g_gtmain_quick_menu_state;
    if (*option != 0) {
        switch (keyboard_input((KbState *)g_gtmain_license_name_kbd_state, (unsigned short *)(option + 2))) {
        case 0:
            name = license->name;
            crt_strcpy(g_gtmain_player_name_entry_buf, name);
            entry = ((char (*)[8][8][28])g_gtmain_license_record_names)[license->group][license->event][license->index];
            crt_strcpy(entry, name);
            printf("license name %d <%s><%s>\n", license->index, name, entry);
            flags = license->flags;
            message = (char *)&g_gtmain_license_session_screen;
            if (flags & 1) {
                message = (char *)&g_gtmain_license_award_screen;
            } else if (flags & 4) {
                message = (char *)&machine_get_screen;
                printf("to get!!!\n");
            }
            menu_stack_push((int)message);
            menu_play_sfx_gtmain(4);
            result = 3;
            break;
        case -2:
            menu_play_sfx_gtmain(6);
            break;
        case -1:
            break;
        }
    }
    return result;
}

/* License name entry: draws the on-screen keyboard for the licence holder's name. */

void keyboard_draw();

int license_name_entry_draw(int ot, int x, int y, int fb_y, int shade)
{
    keyboard_draw(ot, (int)g_gtmain_license_name_kbd_state, x + 0x20, y + 0x38, shade);
    return 0;
}

int license_name_entry_init(void)
{
    KbState *kb;

    kb = (KbState *)g_gtmain_license_name_kbd_state;
    gtmain_keyboard_state_init(kb, 0xb, 0x80, (char *)&g_gtmain_quick_menu_next_session_flag);
    keyboard_set_text(kb, g_gtmain_player_name_entry_buf);
    return 0;
}

/* Licence-acquired screen: steps its timer and title, and after 90 frames a button press leaves it. */

struct GTScreenDescriptor;

int license_acquired_update(void)
{
    struct InputState *input = (struct InputState *)g_gtmain_menu_runner_ptr;
    struct LicenseAcquiredState *state;
    int result;
    char *next;

    menu_bgm_poll();
    state = (struct LicenseAcquiredState *)g_gtmain_quick_menu_state;
    spin_object_update(state->spin_object, 0);
    result = 0;
    if (input->active) {
        step_title_animation();
        switch (state->timer) {
        case 30:
            menu_play_sfx_gtmain(1);
            state->title_anim_countdown = 8;
            state->timer++;
            break;
        case 60:
            state->timer++;
            break;
        case 90:
            if (input->pressed & 0xff0f) {
                next = (char *)&machine_get_screen;
                if (!(state->flags & 4)) {
                    next = (char *)&g_gtmain_license_session_screen;
                }
                result = 3;
                menu_stack_push(next);
                menu_play_sfx_gtmain(4);
            }
            break;
        default:
            state->timer++;
            break;
        }
    }
    return result;
}

/* Licence-acquired screen: draws the licence title, the press-a-button prompt and the spinning image. */

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtmain_str_press_any_button[];
#endif
extern char *license_acquired_titles[];
extern char license_acquired_title_palettes[][2];
int menu_pulse_color(int);
void draw_sliding_title(int, int, int, int, int, int);
struct Obj;

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_press_any_button[];
#endif

int license_acquired_draw(int xbuf, int x, int y, int unused, int brightness)
{
    struct LicenseAcquiredState *state = (struct LicenseAcquiredState *)g_gtmain_quick_menu_state;
    char *title = license_acquired_titles[state->license];
    int center = 160;
    if (state->timer >= 31) {
        int offset;
        font_set_face(RACE_FONT_24);
        font_set_mode(0);
        offset = font_string_width(3, title);
        draw_sliding_title(xbuf, x - ((offset >> 1) - center), y + 64, (int)title,
                      license_acquired_title_palettes[state->license][state->title_anim_blink_parity], brightness);
    }
    if (state->timer >= 90) {
#if defined(VERSION_US) || defined(VERSION_EU)
        char *prompt = g_gtmain_str_press_any_button;
#else
        char *prompt = k_gtmain_str_press_any_button;
#endif
        int offset;
        font_set_face(RACE_FONT_12);
        font_set_tint(menu_pulse_color(brightness >> 1));
        offset = font_string_width(2, prompt);
        font_print_string(xbuf, x - ((offset >> 1) - center), y + 204, (int)prompt);
    }
    if (state->show_image == 1) {
        spin_object_draw((int)state->spin_object, xbuf, x + 160, y + 120, 0x8000,
                      (int)g_gtmain_car_staging_buf_2, 9, 0x4018, 6, 0x7fd3, 0x122, 64, 64);
    }
    return 0;
}

/* Sets up the licence-acquired screen: resets its timer, shows its image, starts its spinning
   object a quarter turn on and switches to menu track 15. */


int license_acquired_init(void)
{
     /* keeps g_gtmain_quick_menu_state address materialization in prologue */

    ((struct LicenseAcquiredState *)g_gtmain_quick_menu_state)->timer = 0;
    ((struct LicenseAcquiredState *)g_gtmain_quick_menu_state)->show_image = 1;
    pad_info_act_gtos_alias((int)((struct LicenseAcquiredState *)g_gtmain_quick_menu_state)->spin_object);
    ((short *)((struct LicenseAcquiredState *)g_gtmain_quick_menu_state)->spin_object)[0] += 0x400;
    menu_bgm_stop();
    menu_bgm_play(0xf);
    return 0;
}
