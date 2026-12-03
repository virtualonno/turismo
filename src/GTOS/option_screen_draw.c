#include "menu_list.h"
#include "scroll_menu.h"
#include "gtos_internal.h"
/* Option screen: draw handler; lays out the option menu, draws the shown pages and the window. */
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern struct MenuList g_gtos_opt_page_carousel_jp;
void draw_menu_background(int ot, int x, int y, int r, int g, int b);
void option_draw_page(int mode, int screen, int x, int y, int state, int brightness);
void font_set_code(int code);

int option_screen_draw(int screen, int x, int y, int state, int brightness)
{
    struct Info shown;
    int page;
    int page_x;
    char next;
    int next_x;

    font_set_code(0);
    menu_list_draw(&shown, screen + 8, &g_gtos_opt_page_carousel_jp, x + 0xa0, y + 0x3d, brightness, 1);
    page = shown.current;
    page_x = shown.x;
    option_draw_page(page, screen, page_x, y, state, shown.alpha);
    next = shown.previous;
    if (next >= 0) {
        next_x = shown.prev_x;
        option_draw_page(next, screen, next_x, y, state, shown.prev_alpha);
    }
    draw_menu_background(screen + 0x3e80, x, y, brightness, brightness, brightness);
    return 0;
}
#else
/* Keep int g/b here: unsigned char parameters add an andi 0xff at the call site. */
void draw_menu_background(int ot, int x, int y, int r, int g, int b);
void font_set_code(int code);
extern char g_gtos_opt_page_carousel_west[];
void option_draw_page(int mode, int screen, int x, int y, int state, int brightness);

int option_screen_draw_west(int screen, int x, int y, int state, int brightness)
{
    struct Info shown;
    int page;
    int page_x;
    char next;
    int next_x;
    int color;

    font_set_code(0);
    menu_list_draw(&shown, screen + 8, (struct MenuList *)g_gtos_opt_page_carousel_west, x + 0xa0, y + 0x3d, brightness, 1);
    page = shown.current;
    page_x = shown.x;
    option_draw_page(page, screen, page_x, y, state, shown.alpha);
    next = shown.previous;
    if (next >= 0) {
        next_x = shown.prev_x;
        option_draw_page(next, screen, next_x, y, state, shown.prev_alpha);
    }
    draw_menu_background(screen + 0x3e80, x, y, color, color, color);
    return 0;
}
#endif

/* Entering the option screen: points the options at their place in the save data, resets the page carousel and starts its music. */

#ifndef VERSION_US
#include <sys/types.h>
#include <stdio.h>
#include "options.h"
extern struct MenuList g_gtos_opt_page_carousel_jp;
extern signed char g_gtos_option_subpage_active;
extern char g_gtos_options_ptr[];
extern char g_gtos_save_game_ram[];
#ifdef VERSION_EU
extern BgmMenuItem g_gtos_opt_bgm_items_eu[];
extern struct ScrollMenu g_gtos_opt_bgm_menu_eu;
int music_track_count(void);
int music_track_title_eu(int);
#endif
void shell_xa_play(int track_id);
void menu_list_reset(struct MenuList *list);

int option_screen_enter(void)
{
#ifdef VERSION_EU
    int count;
    int i;
    BgmMenuItem *items;

    count = music_track_count();
    g_gtos_opt_bgm_menu_eu.count = 10;
    if (count > 26) {
        count = 26;
    }
    items = g_gtos_opt_bgm_items_eu;
    for (i = 0; i < count; i++) {
        items[i].label = (char *)music_track_title_eu(i);
    }
    *(char *)&g_gtos_option_subpage_active = 0;
    *(struct Options **)g_gtos_options_ptr = (struct Options *)(g_gtos_save_game_ram + 27416);
    menu_list_reset(&g_gtos_opt_page_carousel_jp);
    shell_xa_play(7);
    return 0;
#else
    short base;
    int view_volume;
    struct Options *options;

    /* preserves g_gtos_save_game_ram base address materialization before printf */
    base = (int)g_gtos_save_game_ram;
    view_volume = ((struct Options *)(g_gtos_save_game_ram + 27416))->view_volume;
    options = (struct Options *)(g_gtos_save_game_ram + 27416);
    printf("view volume %d\n", view_volume);
    *(char *)&g_gtos_option_subpage_active = 0;
    *(struct Options **)g_gtos_options_ptr = options;
    menu_list_reset(&g_gtos_opt_page_carousel_jp);
    shell_xa_play(7);
    return 0;
#endif
}
#endif
