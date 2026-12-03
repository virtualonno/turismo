#include <sys/types.h>
#include <stdio.h>
#include "menu_scroll.h"
#include "menu_input.h"
#include "gtmain_internal.h"
#include "record_entry.h"
#include "gt_crt.h"
#include "machine_get.h"
#include "race_menu_root.h"
#include "archive.h"
#include "texture_sprite.h"
#include "license_icon.h"
#include "race_font.h"
/* License records screen: tab and list input. */

int tab_bar_input(char *, unsigned short *);

int license_records_update(void)
{
    struct InputState *input = (struct InputState *)g_gtmain_menu_runner_ptr;
    int ret = 0;
    menu_bgm_poll();
    if (input->active != 0) {
        int choice;
        kanji_enable();
        tab_bar_input(g_gtmain_records_course_grid_state, &input->edge_mask);
        choice = scroll_menu_input((struct ScrollMenu *)g_gtos_frontend_scroll_state, &input->edge_mask);
        scroll_menu_clamp_window((struct ScrollMenu *)g_gtos_frontend_scroll_state);
        if (choice == SCROLL_MENU_CANCEL) {
            menu_play_sfx_gtmain(2);
            ret = 1;
        } else if (choice != SCROLL_MENU_NONE) {
            menu_play_sfx_gtmain(4);
            ret = 1;
        }
    }
    return ret;
}

#ifdef VERSION_EU
extern Icon k_gtmain_license_tier_icons[];
#define TIER_ICONS k_gtmain_license_tier_icons
#else
extern void *k_gtmain_license_tier_icons[];
#define TIER_ICONS k_gtmain_license_tier_icons
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_loc_string_block[];
#define SESSION_FMT (g_gtmain_loc_string_block + 0x9a2)
#else
extern char k_gtmain_fmt_session_num[];
#define SESSION_FMT k_gtmain_fmt_session_num
#endif
int license_test_names();
int menu_palette_color_gtmain();
void draw_kanji_string_gtmain(int ot, int x, int y, unsigned char *str);
int kanji_string_width_gtmain(int str);
#if defined(VERSION_US) || defined(VERSION_EU)
void draw_west_label_if_enabled(int ot, int x, int y, int text);
int west_label_width(int text);
#endif
int font_text_width_spaced_gtos_us();
void draw_sprite(TextureSprite *sprite, unsigned int *ot, int x, int y, unsigned char shade);
int draw_record_row();
void font_set_face();
void font_set_mode();
void font_set_tint(unsigned int rgb);
int font_print_string();

void draw_license_test_records(void *ot, int x, int y, int shade, int index, char *list, RecordEntry *entries)
{
    char text[256];
    int *names;
    int i;
    int rank;
    int row;
    int top;
    int tone;
    int width;
    int indent;
    int half;
    Icon *icons;
    int car;
    int flags;
    int tiers;

    names = (int *)license_test_names();
    font_set_mode(2);
#if defined(VERSION_US) || defined(VERSION_EU)
    half = shade >> 1;
    font_set_tint(menu_palette_color_gtmain(3, half));
#else
    font_set_tint(menu_palette_color_gtmain(3, shade >> 1));
#endif
    font_set_face(RACE_FONT_12);
    crt_sprintf_gtos_alias(text, SESSION_FMT, index + 1);
#if defined(VERSION_US) || defined(VERSION_EU)
    font_print_string(ot, x - (font_text_width_spaced_gtos_us(2, text, 0) >> 1), y + 48, text);
    width = west_label_width(names[index]);
    font_set_tint(menu_palette_color_gtmain(6, half));
    draw_west_label_if_enabled(ot, x - (width >> 1), y + 63, names[index]);
#else
    width = (font_text_width_spaced_gtos_us(2, text, 0) >> 1) + 48;
    font_print_string(ot, x - width, y + 50, text);
    indent = (kanji_string_width_gtmain(names[index]) >> 1) - 24;
    draw_kanji_string_gtmain(ot, x - indent, y + 66, names[index]);
#endif

    rank = list[2];
    if (rank >= 0) {
        icons = (Icon *)TIER_ICONS;
        tiers = 3;
        car = -1;
        flags = 1;
        i = 0;
        do {
            top = *(short *)(list + 98 + i * 2);
            tone = (unsigned char)list[i + 26];
            row = tiers - rank;
            if (row <= 0) {
                row = 1;
            }
            draw_sprite(row * 16 + (int)icons, ot, x - 107, top + 6, tone);
            draw_record_row(ot, rank, 8, x - 122, top - 5, tone, &entries[rank], entries[rank].time, car, flags, 0);
            i++;
        } while ((rank = list[i + 2]) >= 0);
    }
}

/* The license records screen: the selected test's ranking beside its neighbour
 * as the panel slides, under the header list. */



#define MAKE_PANEL_RECT(x0_, y0_, x1_, y1_) ({ \
    PanelRect _r; \
    _r.x0 = (x0_); \
    _r.y0 = (y0_); \
    _r.x1 = (x1_); \
    _r.y1 = (y1_); \
    _r; \
})

#if defined(VERSION_US) || defined(VERSION_EU)
#define HEADER_Y_OFFSET 56
#else
#define HEADER_Y_OFFSET 65
#endif

extern RecordEntry (*g_gtmain_license_records_group_ptr)[LICENSE_TEST_RANKS];
void draw_vertical_gradient(int ot, int x, int y, int w, int h, int bright, unsigned char r0, unsigned char g0, unsigned char b0, unsigned char r1, unsigned char g1, unsigned char b1);
void scroll_menu_draw();
void menu_list_draw();
int draw_rect_poly();

int license_records_draw(int ot, int x, int y, int state, int alpha)
{
    PanelSlotLayout layout;
    int buf[38];
    PanelRect rect;
    int idx;

    menu_list_draw(&layout, ot, g_gtmain_records_course_grid_state, x + 160, y + HEADER_Y_OFFSET, alpha, 1);
    idx = layout.id[1];
    if (idx >= 0) {
        scroll_menu_draw(ot, g_gtos_frontend_scroll_state, layout.x1, y + 100, state, layout.alpha[1], 1, buf);
        draw_license_test_records(ot, layout.x1, y, layout.alpha[1], idx, buf, g_gtmain_license_records_group_ptr[idx]);
    }
    idx = layout.id[0];
    scroll_menu_draw(ot, g_gtos_frontend_scroll_state, layout.x0, y + 100, state, layout.alpha[0], 1, buf);
    draw_license_test_records(ot, layout.x0, y, layout.alpha[0], idx, buf, g_gtmain_license_records_group_ptr[idx]);
    rect = MAKE_PANEL_RECT(x, y + 48, x + 319, y + 81);
    draw_rect_poly(ot, &rect, menu_palette_color_gtmain(20, alpha >> 2));
    draw_vertical_gradient(ot + 0x3e80, x, y, 320, 240, alpha, 0, 32, 64, 32, 16, 16);
    return 0;
}

struct ListEntry {
    unsigned char count;
    const void *data;
};
struct LicenseRecordsConfig {
    unsigned char lead_padding[6];
    signed char f6;
    signed char f7;
    unsigned char before_items_padding[0x54 - 8];
    struct RecordsTabBarItem items[8];
    struct ListEntry entries[8];
};
struct LicenseRecordsTabBar {
    unsigned char count;
    unsigned char f1;
    unsigned char pad[6];
    struct RecordsTabBarItem *items;
    unsigned char f0c;
    unsigned char f0d;
};
struct LicenseRecordsScrollList {
    unsigned char count;
    const void *data;
    unsigned char f8;
    unsigned char f9;
    unsigned char fa;
};

extern char g_gtmain_quick_menu_state[];
extern char k_gtmain_empty_label_str[];
extern RecordEntry (*g_gtmain_license_records_group_ptr)[LICENSE_TEST_RANKS];

int license_records_init(void)
{
    struct LicenseRecordsScrollList *list = (struct LicenseRecordsScrollList *)g_gtos_frontend_scroll_state;
    struct LicenseRecordsTabBar *m = (struct LicenseRecordsTabBar *)g_gtmain_records_course_grid_state;
    int n;
    struct LicenseRecordsConfig *cfg = (struct LicenseRecordsConfig *)g_gtmain_quick_menu_state;
    int i;

    n = cfg->f7;

    g_gtmain_license_records_group_ptr = (RecordEntry (*)[LICENSE_TEST_RANKS])(g_gtmain_license_record_names + cfg->f6 * 0x700);
    for (i = 0; i < 8; i++) {
        ((volatile struct RecordsTabBarItem *)cfg->items)[i].f0 = 3;
    }
    tab_bar_reset((struct MenuState *)m);
    m->items = cfg->items;
    m->count = 8;
    m->f1 = n;
    m->f0d = n;
    for (i = 0; i < 8; i++) {
        cfg->entries[i].count = 8;
        cfg->entries[i].data = k_gtmain_empty_label_str;
    }
    list->f9 = 18;
    list->fa = 8;
    list->count = 8;
    list->data = cfg->entries;
    scroll_menu_reset_gtmain((struct ScrollMenu *)list);
    return 0;
}

/* Shows a license test's result after the run and returns what the player chose next. */
extern char g_gtmain_license_result_assets_loaded[];
extern struct GTScreenDescriptor g_gtmain_license_session_screen;
extern struct GTScreenDescriptor g_gtmain_menu_root_screen_desc;
extern char g_gtmain_menu_work_area[];
extern char g_gtmain_license_result_tim_buf[];
/* The license result screens' state, kept in g_gtmain_quick_menu_state while they run. */
struct LicenseResultState {
    char title_slot_padding[4];
    signed char medal;
    signed char slot;
    unsigned char license_class;
    unsigned char test;
    signed char choice;
    char show_image;
    unsigned char flags;
    char next_test;
    char pad0c[36];
    MachineGetState machine_get;
};

#define LICENSE_RESULT_STATE ((struct LicenseResultState *)g_gtmain_quick_menu_state)
int race_menu_run_loop();
int archive_read_header();
int archive_load_entry();
void xa_init_stream_sector();
void cd_set_drive_mode(u_char mode);
void xa_stop(int wait);


int license_result_update(void);
int license_result_draw(int, int, int, int, int);
int license_result_init(void);
int menu_screen_noop(void);

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_license_title_buf[];
void xa_init_stream_sector_west();
#else
extern char g_gtmain_jp_license_title_buf[];
#endif
#ifdef VERSION_EU
int race_menu_run_loop_eu();
#endif

struct GTScreenDescriptor g_gtmain_license_result_screen = {
    0,
#if defined(VERSION_US) || defined(VERSION_EU)
    g_gtmain_license_title_buf,
#else
    g_gtmain_jp_license_title_buf,
#endif
    license_result_update,
    license_result_draw,
    license_result_init,
    menu_screen_noop,
    18,
};

int license_result_menu(int medal, int slot, int flags)
{
    char loaded;
    struct LicenseResultState *state;
    int name;
    ArchiveHeader *header;
    unsigned int size;
    int buf;
    int screen;
    int base_sector;
    unsigned char license_class;
    unsigned char test;
    int choice;

    loaded = *(char *)g_gtmain_license_result_assets_loaded;
    state = LICENSE_RESULT_STATE;
    if (loaded == 0) {
        *(char *)g_gtmain_license_result_assets_loaded = 1;
        cd_set_drive_mode(0x80);
        name = (int)"arcade2.file";
        header = (ArchiveHeader *)archive_read_header(crt_getenv(name), (int)&base_sector, (int)(char *)&g_gtmain_menu_work_area, 0x1000);
        size = header->entries[5].size;
        buf = (int)g_gtmain_license_result_tim_buf;
        archive_load_entry(crt_getenv(name), header, base_sector, 5, buf, (size + 3) & -4);
        tim_upload_image(buf, 0x1ff0180, -1, 0x10001c0, -1, 1);
    }
    printf("license result menu\n");
    screen = (int)(char *)&g_gtmain_license_session_screen;
    license_class = *(unsigned char *)&g_gtmain_active_series_or_license_class;
    test = *(unsigned char *)&g_gtmain_active_round_or_license_test;
    LICENSE_RESULT_STATE->medal = medal;
    LICENSE_RESULT_STATE->slot = slot;
    LICENSE_RESULT_STATE->flags = flags;
    LICENSE_RESULT_STATE->license_class = license_class;
    LICENSE_RESULT_STATE->test = test;
    machine_get_setup(&state->machine_get, 1, (struct GTScreenDescriptor *)screen, 0x12, 0);
    LICENSE_RESULT_STATE->next_test = 0;
#if defined(VERSION_US) || defined(VERSION_EU)
    if (medal <= 0)
#else
    if (medal < 0)
#endif
        race_menu_set_initial_screen(screen);
    else
        race_menu_set_initial_screen((int)&g_gtmain_license_result_screen);
    race_menu_set_root((struct MenuContext *)g_gtmain_menu_root_ctx, &g_gtmain_menu_root_screen_desc);
#if defined(VERSION_US) || defined(VERSION_EU)
    xa_init_stream_sector_west();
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
    choice = state->choice;
    return choice;
}
