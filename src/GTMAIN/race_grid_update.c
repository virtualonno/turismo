#include "scroll_menu.h"
#include "menu_scroll.h"
#include "menu_input.h"
#include "menu.h"
#include "gtmain_internal.h"
#include "car_preview.h"
#include "race_entry.h"
#include "race_font.h"
#include "time_record_def.h"
#include "screen_rect.h"
#include "arcade_unlock.h"
#include "quick_menu.h"
#include "record_entry.h"

/* Race grid screen: menu input while the car on show spins. */

void menu_bgm_poll(void);
void spin_quick_menu_car(void);
void menu_play_sfx(int sfx_id);

int race_grid_update(void)
{
    struct InputState *input = (struct InputState *)g_gtmain_menu_runner_ptr;
    int ret = 0;
    menu_bgm_poll();
    spin_quick_menu_car();
    g_gtmain_quick_menu_show_car_flag = 0;
    if (input->active != 0) {
        g_gtmain_quick_menu_show_car_flag = 1;
        switch (scroll_menu_input(&g_gtmain_race_grid_menu_screen.menu, &input->edge_mask)) {
        case SCROLL_MENU_NONE:
            break;
        case SCROLL_MENU_CANCEL:
            g_gtmain_quick_menu_show_car_flag = 0;
            menu_play_sfx(2);
            ret = 1;
            break;
        default:
            g_gtmain_quick_menu_show_car_flag = 0;
            menu_play_sfx(4);
            ret = 1;
            break;
        }
    }
    return ret;
}

/* Draws the "check grid" screen: one numbered row per grid position with the car starting there,
 * and the selected row's car turning beside the list. */

void scroll_menu_draw(int ot, void *m, int x, int y, int state, int bright, int record_layout, void *layout);
void font_set_mode(int mode);
void font_set_face(int font);
int menu_palette_color(int index, int level);
void font_set_tint(unsigned int rgb);
int menu_gray_color(int level);
int menu_pulse_channel(int channel, int scale);
int font_text_width_spaced(int face, char *text, int spacing);
int draw_spaced_text(int ot, int x, int y, int text, int spacing);
int car_name_by_index(int car_index);

int race_grid_draw(int ot, int x, int y, int state, int bright)
{
    ScrollMenuLayout layout;
    char label[2] = { 0, 0 };
    struct RaceEntry *entry;
    int row;
    int car;
    int alpha;
    int selected;
    int color;
    int name;
    int indent;

    scroll_menu_draw((int)(ot + 4), &g_gtmain_race_grid_menu_screen.menu, x + 32, y + 72, state, bright, 1, &layout);
    font_set_mode(0);
    font_set_face(RACE_FONT_12);
    for (row = 0; row < 6; row++) {
        label[0] = row + '1';
        alpha = layout.alpha[row];
        selected = row == g_gtmain_race_grid_menu_screen.menu.selected;
        font_set_tint(menu_palette_color(6, alpha));
        color = menu_gray_color(alpha);
        if (selected) {
            font_set_tint(menu_palette_color(6, menu_pulse_channel(PULSE_CH_R, alpha)));
            color = menu_gray_color(menu_pulse_channel(PULSE_CH_R, alpha));
        }
        indent = (font_text_width_spaced(2, (int)label, 0) >> 1) - 32;
        draw_spaced_text(ot, x - indent, layout.y[row], (int)label, 0);
        for (car = 0, entry = g_gtmain_race_entries; car < 6; car++, entry++) {
            if ((unsigned char)entry->grid_slot == row) {
                name = car_name_by_index((unsigned short)entry->id);
                font_set_tint(color);
                draw_spaced_text(ot, x + 48, layout.y[row], name, 0);
                if ((g_gtmain_quick_menu_show_car_flag == 1) & selected) {
                    draw_car_preview(ot + 8, x + 196, y + 136, g_gtmain_quick_menu_car_yaw, 520, car, 3, 2);
                }
                break;
            }
        }
    }
    return 0;
}

/* Race grid screen: menu set up on entry. */

asm("\t.extern\tg_gtmain_race_grid_menu_screen, 44\n");

int race_grid_init(void)
{
    scroll_menu_reset_gtmain(&g_gtmain_race_grid_menu_screen.menu);
    return 0;
}

void draw_backdrop(int ot, int x, int y, int alpha)
{
    draw_gradient_rect(ot + 0x3e80, x, y, 320, 240, alpha, 0, 32, 64, 32, 16, 16);
}

/* Course ranking screen: tab and list input. */

struct TabBarState;
struct MenuButtons;
int tab_bar_input(struct TabBarState *, struct MenuButtons *);

int course_ranking_update(void)
{
    struct InputState *input = (struct InputState *)g_gtmain_menu_runner_ptr;
    int ret = 0;
    menu_bgm_poll();
    if (input->active != 0) {
        int choice;
        tab_bar_input(frontend_grid_state, &input->edge_mask);
        choice = scroll_menu_input((struct ScrollMenu *)g_gtos_frontend_scroll_state, &input->edge_mask);
        scroll_menu_clamp_window((struct ScrollMenu *)g_gtos_frontend_scroll_state);
        if (choice == SCROLL_MENU_CANCEL) {
            menu_play_sfx(2);
            ret = 1;
        } else if (choice != SCROLL_MENU_NONE) {
            menu_play_sfx(4);
            ret = 1;
        }
    }
    return ret;
}

char *strip_arcade_course_prefix(char *name);
void draw_record_row(void *ot, int rank, int maximum, int x, int y, int intensity, char *name, int speed, int car, int flags, int fullHeight);
int find_course_by_name(char *name);
int course_name_by_index(int course_index);

void draw_course_ranking(void *ot, int x, int y, int bright, int course, ScrollMenuLayout *layout, struct TimeRecord *ranks, char **courses, int highlight)
{
    char *title;
    int i;
    int rank;
    struct TimeRecord *entry;
    int row_y;
    int alpha;
    int flag;

    font_set_mode(2);
    font_set_tint(menu_palette_color(3, bright >> 1));
    if (highlight != 0) {
        font_set_tint(menu_palette_color(6, menu_pulse_channel(PULSE_CH_R, bright >> 1)));
    }
    font_set_face(RACE_FONT_12);
    title = strip_arcade_course_prefix(course_name_by_index(find_course_by_name(courses[course])));
    draw_spaced_text(ot, x - (font_text_width_spaced(2, title, 0) >> 1), y + 0x30, title, 0);
    for (i = 0; (rank = layout->idx[i]) >= 0; ++i) {
        /* local constant preserves argument setup order into draw_record_row */
        flag = 1;
        row_y = layout->y[i];
        alpha = layout->alpha[i];
        entry = &ranks[rank];
        draw_record_row(ot, rank, 8, x - 0x7a, row_y, alpha, entry->name, entry->time, entry->car, 0, flag);
    }
}

struct CourseRankingTabState {
    signed char f0;
    signed char f1;
    short f2;
    short f4;
    short f6;
    short f8;
    unsigned char fa;
    unsigned char fb;
    unsigned char pad[4];
};
extern signed char g_gtmain_quick_menu_kind;
extern signed char g_gtmain_records_selected_course;
struct ChoiceDraw;
struct MenuList;
void menu_list_draw(void *out, int ot, struct MenuList *choice, int x, int y, int alpha, int flags);
void *draw_rect_poly(unsigned int *ot, unsigned int *rect, unsigned int color);

enum {
    QUICK_MENU_RANKING_HIFI = 8
};

int course_ranking_draw(void *ot, int x, int y, int fb_y, int alpha)
{
    struct CourseRankingTabState tab;
    unsigned char buf[152];
    ScreenRect r;
    char *base;
    void *info;
    int idx;
    if (g_gtmain_quick_menu_kind == QUICK_MENU_RANKING_HIFI) {
        base = g_gtmain_sim_time_attack_rankings;
        info = &k_gtmain_ranking_hifi_course_names;
    } else {
        base = g_gtmain_arcade_time_attack_rankings;
        info = &k_gtmain_ranking_course_names;
    }
    menu_list_draw(&tab, ot, &frontend_grid_state, x + 160, y + 56, alpha, 1);
    idx = tab.f1;
    if (idx >= 0) {
        scroll_menu_draw((int)ot, &g_gtos_frontend_scroll_state, tab.f6, y + 76, fb_y, tab.fb, 1, buf);
        draw_course_ranking(ot, tab.f6, y, tab.fb, idx, buf, base + idx * 180 + 20, info, idx == g_gtmain_records_selected_course);
    }
    idx = tab.f0;
    scroll_menu_draw((int)ot, &g_gtos_frontend_scroll_state, tab.f2, y + 76, fb_y, tab.fa, 1, buf);
    draw_course_ranking(ot, tab.f2, y, tab.fa, idx, buf, base + idx * 180 + 20, info, idx == g_gtmain_records_selected_course);
    r = screen_rect_make(x, y + 48, x + 319, y + 64);
    draw_rect_poly((unsigned int *)ot, (unsigned int *)&r, menu_palette_color(5, alpha >> 1));
    draw_backdrop(ot, x, y, alpha);
    return 0;
}

/* Init of the Records screen showing course rankings: the course grid and its empty scroll rows. */

struct RecordsMenuItem {
    volatile unsigned char flags;
    unsigned char pad[11];
};

struct RankingRecordsWork {
    struct ScrollMenuItem rows[65];
    struct RecordsMenuItem items[8];
};

struct RecordsMenu {
    unsigned char count;
    unsigned char selected;
    unsigned char pad[6];
    struct RecordsMenuItem *items;
    unsigned char nav_flags;
    unsigned char prev_selected;
};

extern char g_gtmain_menu_work_area[];
extern char k_gtmain_empty_label_str[];

int ranking_records_init(void)
{
    struct ScrollMenu *list = (struct ScrollMenu *)g_gtos_frontend_scroll_state;
    struct RecordsMenu *menu = (struct RecordsMenu *)frontend_grid_state;
    struct RankingRecordsWork *work = (struct RankingRecordsWork *)g_gtmain_menu_work_area;
    struct QuickMenuState *state = (struct QuickMenuState *)g_gtmain_quick_menu_state;
    int item_count;
    int row_count;
    int i;

    if (state->kind == 8) {
        item_count = 3;
        for (i = 0; i < 3; i++) {
            work->items[i].flags = 3;
        }
        row_count = 8;
    } else {
        item_count = 8;
        for (i = 0; i < 8; i++) {
            work->items[i].flags = 0x43;
            if (arcade_entry_unlocked(i)) {
                work->items[i].flags &= 0x3f;
            }
        }
        row_count = 8;
    }
    tab_bar_reset((struct TabBarState *)menu);
    menu->items = work->items;
    menu->count = item_count;
    menu->selected = state->course;
    menu->prev_selected = state->course;
    {
        struct ScrollMenuItem *p = work->rows;
        for (i = 0; i < row_count; i++) {
            (p + i)[1].flags = 8;
            (p + i)[1].data = k_gtmain_empty_label_str;
        }
    }
    list->count = row_count;
    list->items = work->rows + 1;
    scroll_menu_reset_gtmain(list);
    return 0;
}

/* Update of the challenge Records screen: scrolls its list and leaves on cancel or a choice. */

int challenge_records_update(void)
{
    char *pad = g_gtmain_menu_runner_ptr;
    int ret = 0;
    menu_bgm_poll();
    if (pad[0] != 0) {
        int r = scroll_menu_input((struct ScrollMenu *)g_gtos_frontend_scroll_state, pad + 2);
        scroll_menu_clamp_window(g_gtos_frontend_scroll_state);
        if (r == -2) {
            menu_play_sfx(2);
            ret = 1;
        } else if (r != -1) {
            menu_play_sfx(4);
            ret = 1;
        }
    }
    return ret;
}

struct ChallengeRecordsLayout {
    short width;
    signed char index[24];
    unsigned char scale[24];
    short x[24];
    short y[24];
};


int challenge_records_draw(int ot, int base_x, int base_y, int state, int fade)
{
    struct ChallengeRecordsLayout layout;
    struct ChallengeRecordsLayout *lp;
    RecordEntry *entries;
    signed char *pi;
    unsigned char *ps;
    int kind;
    int i;
    int index;
    int y;
    int scale;
    int flag;

    kind = 1;
    entries = (RecordEntry *)((struct ScrollMenuItem *)g_gtmain_menu_work_area)->data;
    if (g_gtmain_quick_menu_kind == SPEED_TEST_MAX_SPEED) {
        kind = 5;
    }
    lp = &layout;
    scroll_menu_draw((int)ot, g_gtos_frontend_scroll_state, base_x + 160, base_y + 72, state, fade, 1, lp);
    font_set_mode(2);
    index = layout.index[0];
    if (index >= 0) {
        flag = 1;
        pi = layout.index;
        ps = layout.scale;
        i = 0;
        do {
            RecordEntry *entry;
            entry = &entries[index];
            y = lp->y[i];
            scale = *ps;
            draw_record_row(ot, index, ((struct ScrollMenuItem *)g_gtmain_menu_work_area)->flags, base_x + 38, y, scale, entry, entry->time, entry->id, kind, flag);
            pi++;
            ps++;
            i++;
            index = *pi;
        } while (index >= 0);
    }
    draw_backdrop(ot, base_x, base_y, fade);
    return 0;
}

int challenge_records_init(void)
{
    struct ScrollMenuItem *entries = (struct ScrollMenuItem *)g_gtmain_menu_work_area;
    struct ScrollMenuItem *list = (struct ScrollMenuItem *)g_gtos_frontend_scroll_state;
    const void *data;
    int count;
    int i;

    switch (g_gtmain_quick_menu_kind) {
    case SPEED_TEST_400M:
        count = SPEED_TEST_RANKS;
        data = speed_test_400m_records;
        break;
    case SPEED_TEST_1000M:
        count = SPEED_TEST_RANKS;
        data = speed_test_1000m_records;
        break;
    default:
        count = SPEED_TEST_RANKS;
        data = speed_test_max_speed_records;
        break;
    }
    entries->flags = count;
    entries->data = (void *)data;
    for (i = 0; i < count; i++) {
        entries[i + 1].flags = 8;
        entries[i + 1].data = (void *)k_gtmain_empty_label_str;
    }
    list->data = entries + 1;
    list->flags = count;
    scroll_menu_reset_gtmain((struct ScrollMenu *)list);
    return 0;
}

/* Update of the Records screen showing course times: moves the course grid and leaves on either button pair. */


int time_records_update(void)
{
    struct InputState *pad = (struct InputState *)g_gtmain_menu_runner_ptr;
    int ret = 0;
    menu_bgm_poll();
    if (pad->active != 0) {
        unsigned short buttons;
        tab_bar_input(frontend_grid_state, (char *)&pad->edge_mask);
        buttons = pad->pressed;
        if (buttons & 0x6000) {
            menu_play_sfx(4);
            ret = 1;
        }
        if (buttons & 0x9000) {
            menu_play_sfx(2);
            ret = 1;
        }
    }
    return ret;
}
