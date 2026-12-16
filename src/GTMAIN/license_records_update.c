#include "gt_config.h"
#include "gt_race_manifests.h"
#include <sys/types.h>
#include <stdio.h>
#include "menu_scroll.h"
#include "menu_input.h"
#include "gtmain_internal.h"
#include "record_entry.h"
#include "gt_crt.h"
#include "machine_get.h"
#include "license_result_state.h"
#include "race_menu_root.h"
#include "archive_io.h"
#include "texture_sprite.h"
#include "license_icon.h"
#include "race_font.h"
#include "cd_xa_stop.h"
/* License records screen: tab and list input. */

struct TabBarState;
struct MenuButtons;
int tab_bar_input(struct TabBarState *, struct MenuButtons *);

int license_records_update(void)
{
    struct InputState *input = (struct InputState *)g_gtmain_menu_runner_ptr;
    int ret = 0;
    menu_bgm_poll();
    if (input->active != 0) {
        int choice;
        kanji_enable();
        tab_bar_input((struct TabBarState *)&frontend_grid_state, &input->edge_mask);
        choice = scroll_menu_input((struct ScrollMenu *)g_gtos_frontend_scroll_state, &input->edge_mask);
        scroll_menu_clamp_window((struct ScrollMenu *)g_gtos_frontend_scroll_state);
        if (choice == SCROLL_MENU_CANCEL) {
            menu_play_sfx(MENU_SFX_BACK);
            ret = 1;
        } else if (choice != SCROLL_MENU_NONE) {
            menu_play_sfx(MENU_SFX_SELECT);
            ret = 1;
        }
    }
    return ret;
}

extern Icon k_gtmain_license_tier_icons[];
#define TIER_ICONS k_gtmain_license_tier_icons
#if GT_LOCALE_WEST
#define SESSION_FMT (g_gtmain_loc_string_block + 0x9a2)
#else
#define SESSION_FMT k_gtmain_fmt_session_num
#endif
int font_text_width_spaced(int face, char *text, int spacing);
void draw_sprite(TextureSprite *sprite, unsigned int *ot, int x, int y, int shade);
void font_set_face(int font);
void font_set_tint(unsigned int rgb);

static void draw_license_test_records(void *ot, int x, int y, int shade, int index, char *list, RecordEntry *entries)
{
    char text[256];
    int *names;
    int i;
    int rank;
    int row;
    ScrollMenuLayout *layout = (ScrollMenuLayout *)list;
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
#if GT_LOCALE_WEST
    half = shade >> 1;
    font_set_tint(menu_palette_color(3, half));
#else
    font_set_tint(menu_palette_color(3, shade >> 1));
#endif
    font_set_face(RACE_FONT_12);
    crt_sprintf_gtos_alias(text, SESSION_FMT, index + 1);
#if GT_LOCALE_WEST
    font_print_string(ot, x - (font_text_width_spaced(2, text, 0) >> 1), y + 48, text);
    width = kanji_string_width(names[index]);
    font_set_tint(menu_palette_color(6, half));
    draw_kanji_string(ot, x - (width >> 1), y + 63, names[index]);
#else
    width = (font_text_width_spaced(2, text, 0) >> 1) + 48;
    font_print_string(ot, x - width, y + 50, text);
    indent = (kanji_string_width(names[index]) >> 1) - 24;
    draw_kanji_string(ot, x - indent, y + 66, names[index]);
#endif

    rank = layout->idx[0];
    if (rank >= 0) {
        icons = (Icon *)TIER_ICONS;
        tiers = 3;
        car = -1;
        flags = 1;
        i = 0;
        do {
            top = layout->y[i];
            tone = layout->alpha[i];
            row = tiers - rank;
            if (row <= 0) {
                row = 1;
            }
            draw_sprite(row * 16 + (int)icons, ot, x - 107, top + 6, tone);
            draw_record_row(ot, rank, 8, x - 122, top - 5, tone, &entries[rank], entries[rank].time, car, flags, 0);
            i++;
        } while ((rank = layout->idx[i]) >= 0);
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

#define HEADER_Y_OFFSET LICENSE_RECORDS_HEADER_Y_OFF

extern RecordEntry (*g_gtmain_license_records_group_ptr)[LICENSE_TEST_RANKS];
void scroll_menu_draw(int ot, void *m, int x, int y, int state, int bright, int record_layout, void *layout);
struct MenuList;
void menu_list_draw(void *out, int ot, struct MenuList *choice, int x, int y, int alpha, int flags);
void *draw_rect_poly(void *ot, const void *rect, unsigned int color);

int license_records_draw(int ot, int x, int y, int state, int alpha)
{
    PanelSlotLayout layout;
    int buf[38];
    PanelRect rect;
    int idx;

    menu_list_draw(&layout, ot, (struct MenuList *)&frontend_grid_state, x + 160, y + HEADER_Y_OFFSET, alpha, 1);
    idx = layout.id[1];
    if (idx >= 0) {
        scroll_menu_draw((int)ot, g_gtos_frontend_scroll_state, layout.x1, y + 100, state, layout.alpha[1], 1, buf);
        draw_license_test_records(ot, layout.x1, y, layout.alpha[1], idx, buf, g_gtmain_license_records_group_ptr[idx]);
    }
    idx = layout.id[0];
    scroll_menu_draw((int)ot, g_gtos_frontend_scroll_state, layout.x0, y + 100, state, layout.alpha[0], 1, buf);
    draw_license_test_records(ot, layout.x0, y, layout.alpha[0], idx, buf, g_gtmain_license_records_group_ptr[idx]);
    rect = MAKE_PANEL_RECT(x, y + 48, x + 319, y + 81);
    draw_rect_poly(ot, &rect, menu_palette_color(20, alpha >> 2));
    draw_gradient_rect(ot + 0x3e80, x, y, 320, 240, alpha, 0, 32, 64, 32, 16, 16);
    return 0;
}

struct LicenseRecordsConfig {
    unsigned char pad_00[6];
    signed char license_group;
    signed char selected_test;
    unsigned char pad_08[0x54 - 8];
    struct RecordsTabBarItem items[8];
    struct ScrollMenuItem entries[8];
};
struct LicenseRecordsScrollList {
    unsigned char count;
    const void *data;
    unsigned char align_flags;
    unsigned char item_height;
    unsigned char item_gap;
};

extern char g_gtmain_quick_menu_state[];

int license_records_init(void)
{
    struct LicenseRecordsScrollList *list = (struct LicenseRecordsScrollList *)g_gtos_frontend_scroll_state;
    struct LicenseRecordsTabBar *m = (struct LicenseRecordsTabBar *)&frontend_grid_state;
    int n;
    struct LicenseRecordsConfig *cfg = (struct LicenseRecordsConfig *)g_gtmain_quick_menu_state;
    int i;

    n = cfg->selected_test;

    g_gtmain_license_records_group_ptr = (RecordEntry (*)[LICENSE_TEST_RANKS])(g_gtmain_license_record_names + cfg->license_group * 0x700);
    for (i = 0; i < 8; i++) {
        /* kept: prevents GCC 2.7.2 loop strength-reduction from folding +84 into IV preheader (+3 insns). */
        ((volatile struct RecordsTabBarItem *)cfg->items)[i].flags = 3;
    }
    tab_bar_reset((struct TabBarState *)m);
    m->items = cfg->items;
    m->count = 8;
    m->selected = n;
    m->previous = n;
    for (i = 0; i < 8; i++) {
        cfg->entries[i].flags = 8;
        cfg->entries[i].data = k_gtmain_empty_label_str;
    }
    list->item_height = 18;
    list->item_gap = 8;
    list->count = 8;
    list->data = cfg->entries;
    scroll_menu_reset_gtmain((struct ScrollMenu *)list);
    return 0;
}

/* Shows a license test's result after the run and returns what the player chose next. */
extern char g_gtmain_license_result_assets_loaded[];
extern char g_gtmain_menu_work_area[];
extern char g_gtmain_license_result_tim_buf[];

#define LICENSE_RESULT_STATE ((struct LicenseResultState *)g_gtmain_quick_menu_state)
void cd_set_drive_mode(u_char mode);

#if GT_LOCALE_WEST
#else
extern char g_gtmain_jp_license_title_buf[];
#endif

struct GTScreenDescriptor g_gtmain_license_result_screen = {
    0,
#if GT_LOCALE_WEST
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
        header = (ArchiveHeader *)archive_read_header((char *)crt_getenv(name), &base_sector, g_gtmain_menu_work_area, 0x1000);
        size = header->entries[5].size;
        buf = (int)g_gtmain_license_result_tim_buf;
        archive_read_entry((char *)crt_getenv(name), header, base_sector, 5, (void *)buf, (size + 3) & -4);
        tim_upload_image(buf, 0x1ff0180, -1, 0x10001c0, -1, 1);
    }
    printf("license result menu\n");
    screen = (int)(char *)&g_gtmain_license_session_screen;
    license_class = *(unsigned char *)&g_gtmain_active_series_or_license_class;
    test = *(unsigned char *)&g_gtmain_active_round_or_license_test;
    LICENSE_RESULT_STATE->rank.medal = medal;
    LICENSE_RESULT_STATE->name_entry_slot = slot;
    LICENSE_RESULT_STATE->flags = flags;
    LICENSE_RESULT_STATE->license_class = license_class;
    LICENSE_RESULT_STATE->test = test;
    machine_get_setup(&state->body.machine_get, 1, (struct GTScreenDescriptor *)screen, 0x12, 0);
    LICENSE_RESULT_STATE->next_test = 0;
#if GT_LOCALE_WEST
    if (medal <= 0)
        race_menu_set_initial_screen(screen);
    else
        race_menu_set_initial_screen((int)&g_gtmain_license_result_screen);
#else
    if (medal < 0)
        race_menu_set_initial_screen(screen);
    else
        race_menu_set_initial_screen((int)&g_gtmain_license_result_screen);
#endif
    race_menu_set_root((struct MenuContext *)g_gtmain_menu_root_ctx, &g_gtmain_menu_root_screen_desc);
    xa_init_stream_sector();
    xa_stop(1);
    race_menu_run_loop();
    xa_stop(1);
    choice = state->choice;
    return choice;
}
