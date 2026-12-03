/* Replay screen: its menu, its screen table and its enter handler. */
#include "scroll_menu.h"

#if defined(VERSION_US) || defined(VERSION_EU)
extern struct ScrollMenuItem g_gtos_replay_menu_items_west[];
extern char g_gtos_loc_strings_buf[];
#define REPLAY_MENU_ITEMS       g_gtos_replay_menu_items_west
#define REPLAY_THEATER_TITLE    (g_gtos_loc_strings_buf + 0x1bad)
#define REPLAY_THEATER_XA_TRACK 6
#else
extern struct ScrollMenuItem g_gtos_replay_menu_items_jp[];
extern char g_gtos_strings_jp[];
#define REPLAY_MENU_ITEMS       g_gtos_replay_menu_items_jp
#define REPLAY_THEATER_TITLE    (g_gtos_strings_jp + 0x13f8)
#define REPLAY_THEATER_XA_TRACK 5
#endif

int replay_screen_update(void);
int replay_screen_draw(int ot, int x, int y, int state, int shade);
int replay_screen_enter(void);
int menu_screen_noop(void);

struct ScrollMenu replay_menu = {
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

void shell_xa_play(int);
void scroll_menu_reset_gtos(struct ScrollMenu *);

int replay_screen_enter(void)
{
    scroll_menu_reset_gtos(&replay_menu);
    shell_xa_play(REPLAY_THEATER_XA_TRACK);
    return 0;
}
