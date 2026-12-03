#include "scroll_menu.h"
#include "gt_screen_descriptor.h"
#include "gtos_internal.h"
/* Replay screen: update handler for its menu (load, edit title, delete, demonstration, exit). */

/* Replay screen: update handler for its menu (load, edit title, delete, demonstration, exit). */
static struct ScrollMenu replay_menu;
extern char g_gtos_mc_screen_desc[];
extern void *k_gtos_demo_replay_screen_desc[];
extern struct GTScreenDescriptor g_gtos_exit_screen;
/* Keep int g/b here: unsigned char parameters add an andi 0xff at the call sites. */
void draw_menu_background(int ot, int x, int y, int r, int g, int b);
void shell_xa_poll(void);
void kanji_enable(void);
int scroll_menu_input(struct ScrollMenu *menu, unsigned short *pad);
void menu_play_sfx(int);
void mc_setup_replay_load(void (*)(void), void (*)(int, int, int, int));
void mc_setup_replay_save(int, int, int, int, int, int, int, int, void (*)(void), void (*)(int, int, int, int));

enum ReplayMenuItem {
    REPLAY_MENU_LOAD,
    REPLAY_MENU_EDIT_TITLE,
    REPLAY_MENU_DELETE,
    REPLAY_MENU_DEMONSTRATION,
    REPLAY_MENU_EXIT
};

static void replay_mc_bg_draw(int screen, int x, int y, int brightness)
{
    int half = brightness >> 1;
    draw_menu_background(screen + 8000, x, y, half, half, half);
    shell_xa_poll();
}

int replay_screen_update(void)
{
    signed char *input = g_gtos_active_menu_ctx;
    int result = 0;

    shell_xa_poll();
    if (*input != 0) {
        kanji_enable();
        switch (scroll_menu_input(&replay_menu, (unsigned short *)(input + 2))) {
        case SCROLL_MENU_CANCEL:
        case REPLAY_MENU_EXIT:
            menu_play_sfx(2);
            result = 1;
            break;
        case REPLAY_MENU_LOAD:
            menu_play_sfx(4);
            mc_setup_replay_load(shell_xa_poll, replay_mc_bg_draw);
            menu_stack_push((struct GTScreenDescriptor *)g_gtos_mc_screen_desc);
            result = 3;
            break;
        case REPLAY_MENU_EDIT_TITLE:
            menu_play_sfx(4);
            mc_setup_replay_save(0, 2, 0, 0, 0, 0, 0, 0, shell_xa_poll, replay_mc_bg_draw);
            menu_stack_push((struct GTScreenDescriptor *)g_gtos_mc_screen_desc);
            result = 3;
            break;
        case REPLAY_MENU_DELETE:
            menu_play_sfx(4);
            mc_setup_replay_save(0, 1, 0, 0, 0, 0, 0, 0, shell_xa_poll, replay_mc_bg_draw);
            menu_stack_push((struct GTScreenDescriptor *)g_gtos_mc_screen_desc);
            result = 3;
            break;
        case REPLAY_MENU_DEMONSTRATION:
            menu_play_sfx(4);
            mc_setup_replay_load(shell_xa_poll, replay_mc_bg_draw);
            menu_stack_push((struct GTScreenDescriptor *)k_gtos_demo_replay_screen_desc);
            result = 3;
            break;
        case SCROLL_MENU_NONE:
            break;
        default:
            menu_play_sfx(4);
            menu_stack_push(&g_gtos_exit_screen);
            result = 3;
            break;
        }
    }
    return result;
}
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtos_loc_strings_buf[];
unsigned char *g_gtos_replay_menu_desc_ptrs[5] = {
    (unsigned char *)(g_gtos_loc_strings_buf + 0x1ad2), (unsigned char *)(g_gtos_loc_strings_buf + 0x1ae6),
    (unsigned char *)(g_gtos_loc_strings_buf + 0x1b04), (unsigned char *)(g_gtos_loc_strings_buf + 0x1b29),
    (unsigned char *)(g_gtos_loc_strings_buf + 0x1b22),
};
#else
extern char k_gtos_jp_replay_watch_help[];
extern char k_gtos_jp_replay_rename_help[];
extern char k_gtos_jp_replay_delete_help[];
extern char k_gtos_jp_replay_demo_help[];
extern char k_gtos_jp_replay_exit_help[];
unsigned char *g_gtos_replay_menu_desc_ptrs[5] = {
    (void *)&k_gtos_jp_replay_watch_help, (void *)&k_gtos_jp_replay_rename_help, (void *)&k_gtos_jp_replay_delete_help, (void *)&k_gtos_jp_replay_demo_help,
    (void *)&k_gtos_jp_replay_exit_help,
};
extern char g_gtos_strings_jp[];
struct ScrollMenuItem g_gtos_replay_menu_items_jp[5] = {
    { 0x0c, 0x05, g_gtos_strings_jp + 0x126c },
    { 0x0c, 0x00, g_gtos_strings_jp + 0x127c },
    { 0x0c, 0x04, g_gtos_strings_jp + 0x12a4 },
    { 0x0c, 0x17, g_gtos_strings_jp + 0x121c },
    { 0x0c, 0x02, g_gtos_strings_jp + 0x0764 },
};
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
struct ScrollMenuItem g_gtos_replay_menu_items_west[5] = {
    { 0x0c, 0x05, g_gtos_loc_strings_buf + 0x1a84 },
    { 0x0c, 0x00, g_gtos_loc_strings_buf + 0x1a9a },
    { 0x0c, 0x04, g_gtos_loc_strings_buf + 0x1aba },
    { 0x0c, 0x17, g_gtos_loc_strings_buf + 0x1a31 },
    { 0x0c, 0x02, g_gtos_loc_strings_buf + 0x0835 },
};
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
void draw_kanji_string(int, int, int, int);
int kanji_string_width(int);
#else
void draw_kanji_string(void *, int, int, unsigned char *);
int kanji_string_width(unsigned char *text);
#endif
int scroll_menu_total_height(const struct ScrollMenu *menu);
#ifdef VERSION_WEST
void font_set_mode(int);
void font_set_face(int);
int menu_gray_color(int);
void font_set_tint(unsigned int);
#endif

int replay_screen_draw(int ot, int x, int y, int state, int shade)
{
    unsigned char *str;
    int panel_offset, label_offset;

    panel_offset = (scroll_menu_total_height(&replay_menu) >> 1) - 120;
    scroll_menu_draw(ot, &replay_menu, x + 76,
                  y - panel_offset,
                  state, shade, 0, 0);
    str = g_gtos_replay_menu_desc_ptrs[replay_menu.selected];
#ifdef VERSION_WEST
    font_set_mode(0);
    font_set_face(2);
    shade >>= 1;
    font_set_tint(menu_gray_color(shade));
    label_offset = (kanji_string_width((int)str) >> 1) - 160;
    draw_kanji_string(ot, x - label_offset, y + 208, (int)str);
#else
    label_offset = (kanji_string_width(str) >> 1) - 160;
    draw_kanji_string((void *)ot, x - label_offset, y + 208, str);
#endif
#if !defined(VERSION_US) && !defined(VERSION_EU)
    draw_menu_background(ot + 8000, x, y, shade >> 1, shade >> 1, shade >> 1);
#else
    draw_menu_background(ot + 8000, x, y, shade, shade, shade);
#endif
    return 0;
}

#if defined(VERSION_US) || defined(VERSION_EU)
extern struct ScrollMenuItem g_gtos_replay_menu_items_west[];
#define REPLAY_MENU_ITEMS       g_gtos_replay_menu_items_west
#define REPLAY_THEATER_TITLE    (g_gtos_loc_strings_buf + 0x1bad)
#define REPLAY_THEATER_XA_TRACK 6
#else
extern struct ScrollMenuItem g_gtos_replay_menu_items_jp[];
#define REPLAY_MENU_ITEMS       g_gtos_replay_menu_items_jp
#define REPLAY_THEATER_TITLE    (g_gtos_strings_jp + 0x13f8)
#define REPLAY_THEATER_XA_TRACK 5
#endif
int replay_screen_enter(void);
int menu_screen_noop(void);
static struct ScrollMenu replay_menu = {
    5, 0, 5, 8, REPLAY_MENU_ITEMS, 1, 14, 5, 1
};
/* GTScreenDescriptor layout: flags, title, update, draw, init, resume, banner_palette. */
void *g_gtos_replay_theater_screen[7] = {
    (void *)0x200,
    REPLAY_THEATER_TITLE,
    (void *)replay_screen_update,
    (void *)replay_screen_draw,
    (void *)replay_screen_enter,
    (void *)menu_screen_noop,
    (void *)0xf,
};
void shell_xa_play(int track_id);
void scroll_menu_reset_gtos(struct ScrollMenu *menu);

int replay_screen_enter(void)
{
    scroll_menu_reset_gtos(&replay_menu);
    shell_xa_play(REPLAY_THEATER_XA_TRACK);
    return 0;
}
