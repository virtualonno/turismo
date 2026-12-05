#include "menu_scroll.h"
#include "car_preview.h"
#include "gt_screen_descriptor.h"
#include "quick_menu.h"
#include "gtmain_internal.h"

#if defined(VERSION_US) || defined(VERSION_EU)
#include "gtmain_race_menu_data_west.inc"
#else
#include "gtmain_race_menu_data_jp.inc"
#endif

extern struct GTScreenDescriptor g_gtmain_menu_exit_screen_desc;
extern char g_gtmain_session_settings[];
void quick_menu_car_preview(int, int, int);
void quick_menu_car_preview_us(int, int, int);
void quick_menu_car_preview_eu(int, int, int);

#if defined(VERSION_US) || defined(VERSION_EU)
extern unsigned char g_gtmain_ghost_visibility_flag;
#endif

#ifdef VERSION_US
#define MENU_PREVIEW_CALLBACK quick_menu_car_preview_us
#elif defined(VERSION_EU)
#define MENU_PREVIEW_CALLBACK quick_menu_car_preview_eu
#else
#define MENU_PREVIEW_CALLBACK quick_menu_car_preview
#endif

#if !defined(VERSION_US) && !defined(VERSION_EU)
void menu_bgm_poll(void);

void quick_menu_car_preview(int ot, int x, int y)
{
    menu_bgm_poll();
    draw_car_preview(ot, x + 0xa0, y + 0x88, -512, 0x208, 0, 2, 1);
}
#endif

#ifdef VERSION_EU
void quick_menu_car_preview_eu(int ot, int x, int y)
{
    menu_bgm_poll();
    draw_car_preview(ot, x + 0xa0, y + 0x88, -512, 0x208, 0, 2, 1);
}
#endif

#ifdef VERSION_US
void menu_bgm_poll();
void quick_menu_car_preview_us(int ot, int x, int y)
{
    menu_bgm_poll();
    draw_car_preview(ot, x + 0xa0, y + 0x88, -512, 0x208, 0, 2, 1);
}
#endif

int quick_menu_update(void)
{
    signed char *pad = g_gtmain_menu_runner_ptr;
    struct QuickMenuState *p = (struct QuickMenuState *)g_gtmain_quick_menu_state;
    int ret = 0;
    int r;

    menu_bgm_poll();
    spin_quick_menu_car();
    if (pad[0] != 0) {
        p->show_car = 1;
        r = scroll_menu_input(p->menu, pad + 2);
        switch (r) {
        case -2:
            if (p->kind == 6) {
                menu_play_sfx(6);
            } else {
                menu_play_sfx(2);
                p->result = -1;
                menu_stack_push(&g_gtmain_menu_exit_screen_desc);
                ret = 3;
            }
            break;
        case -1:
            break;
        default:
            switch (p->actions[r]) {
            case 0:
                menu_play_sfx(4);
                p->result = -1;
                menu_stack_push(&g_gtmain_menu_exit_screen_desc);
                ret = 3;
                break;
            case 3:
                p->result = 1;
                menu_play_sfx(4);
                menu_stack_push(&g_gtmain_menu_exit_screen_desc);
                ret = 3;
                break;
#if defined(VERSION_US) || defined(VERSION_EU)
            case 4:
                menu_play_sfx(5);
                g_gtmain_ghost_visibility_flag ^= 1;
                break;
#endif
            case 2:
                if (p->can_replay != 0) {
                    menu_play_sfx(4);
                    p->result = 0;
                    menu_stack_push(&g_gtmain_menu_exit_screen_desc);
                    ret = 3;
                } else {
                    menu_play_sfx(6);
                }
                break;
#if defined(VERSION_US) || defined(VERSION_EU)
            case 5:
#else
            case 4:
#endif
                p->show_car = 0;
                menu_play_sfx(4);
                mc_prepare_current_replay_save((int)menu_bgm_poll, (int)MENU_PREVIEW_CALLBACK);
                menu_stack_push((struct GTScreenDescriptor *)g_gtos_memcard_screen_desc);
                ret = 3;
                break;
#if defined(VERSION_US) || defined(VERSION_EU)
            case 6:
#else
            case 5:
#endif
                p->show_car = 0;
                menu_play_sfx(4);
                menu_stack_push(&g_gtmain_race_grid_menu_screen.screen);
                ret = 3;
                break;
#if defined(VERSION_US) || defined(VERSION_EU)
            case 7:
#else
            case 6:
#endif
                if (p->kind == 7 || p->kind == 9) {
                    menu_stack_push(&g_gtmain_time_records_screen);
                } else {
                    menu_stack_push(&g_gtmain_course_ranking_screen);
                }
                ret = 3;
                menu_play_sfx(4);
                break;
#if defined(VERSION_US) || defined(VERSION_EU)
            case 9:
#else
            case 8:
#endif
                menu_play_sfx(4);
                menu_stack_push(&g_gtmain_challenge_records_screen);
                ret = 3;
                break;
#if defined(VERSION_US) || defined(VERSION_EU)
            case 8:
#else
            case 7:
#endif
                p->show_car = 0;
                menu_play_sfx(4);
                mc_prepare_ghost_load((int)menu_bgm_poll, (int)MENU_PREVIEW_CALLBACK, *(unsigned char *)g_gtmain_session_settings, current_course, g_gtmain_active_event_kind);
                ret = 3;
                menu_stack_push((struct GTScreenDescriptor *)g_gtos_memcard_screen_desc);
                break;
            }
            break;
        }
    }
    return ret;
}

/* Quick menu screen: the race names, the menu rows (in the Western builds with the ghost row's on/off state)
   and the car preview. */
#include "menu_scroll.h"
#include "scroll_menu.h"
#include "car_preview.h"
#include "quick_menu.h"
#include "race_font.h"

#if defined(VERSION_US) || defined(VERSION_EU)
extern short g_gtmain_us_session_options_block;
extern char g_gtmain_locale_text_bank_off_on[];
extern char g_gtmain_str_menu_ghost[];
void font_set_mode(int mode);
void font_set_face(int font);
int menu_palette_color(int index, int level);
void font_set_tint(unsigned int rgb);
int font_text_width_spaced(int face, char *text, int spacing);
int draw_spaced_text(int ot, int x, int y, int text, int spacing);
#endif

void draw_race_menu_names(int ot, int x, int y, int shade, int show_course);
void scroll_menu_draw(int ot, void *m, int x, int y, int state, int bright, int record_layout, void *layout);

asm("\t.extern\tg_gtmain_quick_menu_state, 20\n");

int quick_menu_draw(int ot, int x, int y, int state, int shade)
{
    struct {
        ScrollMenuLayout m;
        short tail_padding[3];
    } layout;
    struct QuickMenuState *qm = (struct QuickMenuState *)g_gtmain_quick_menu_state;
    int dy;
#if defined(VERSION_US) || defined(VERSION_EU)
    int i;
    int idx;
    char *label;
    int w;
    int ghost_action;
#endif

    draw_race_menu_names(ot, x, y, shade, qm->kind >= 3);
    dy = (scroll_menu_height(qm->menu) >> 1) - 128;
    scroll_menu_draw((int)(ot + 4), qm->menu, x + 32, y - dy, state, shade, 1, &layout.m);

#if defined(VERSION_US) || defined(VERSION_EU)
    ghost_action = 4;
    i = 0;
    idx = layout.m.idx[0];
    if (idx >= 0) {
        unsigned char *opts = (unsigned char *)&g_gtmain_us_session_options_block;
        do {
            if (qm->actions[idx] == ghost_action) {
                label = g_gtmain_locale_text_bank_off_on + 5;
                if (opts[12] == 1) {
                    label = g_gtmain_locale_text_bank_off_on;
                }
                font_set_mode(0);
                font_set_face(RACE_FONT_12);
                font_set_tint(menu_palette_color(6, shade >> 1));
                w = font_text_width_spaced(2, g_gtmain_str_menu_ghost, 1);
                draw_spaced_text(ot, layout.m.x[i] + w + 16, layout.m.y[i], label, 1);
            }
            i++;
            idx = layout.m.idx[i];
        } while (idx >= 0);
    }
#endif

    if (qm->show_car == 1) {
        draw_car_preview(ot + 8, x + 196, y + 136, qm->car_yaw, 520, 0, 3, 2);
    }
    return 0;
}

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

/* One record time row: a rule in the row colour, its label and the record entry's time. */
#include "race_font.h"
#include "box.h"
int menu_palette_color(int index, int level);
int menu_gray_color(int level);
int draw_spaced_text(int ot, int x, int y, int text, int spacing);
void draw_record_row(void *ot, int rank, int maximum, int x, int y, int intensity, char *name, int speed, int car, int flags, int fullHeight);
void font_set_face(int font);
void font_set_tint(unsigned int rgb);
void *draw_rect_outline(void *ot, const void *rect, unsigned int color);

typedef struct TimeEntry {
    char lead_padding[12];
    int time;
    unsigned short flags;
} TimeEntry;

void draw_record_time(int layer, int x, int y, int fade, TimeEntry *entry, const char *label, int colour)
{
    Box box;
    Box bounds;
    short top, right;
    int left, half;

    font_set_face(RACE_FONT_12);
    top = y - 2;
    right = x + 197;
    left = x - 122;
    bounds.edges.left = left;
    bounds.edges.top = top;
    bounds.edges.right = right;
    bounds.edges.bottom = top;
    box = bounds;
    draw_rect_outline(layer, &box, menu_palette_color(colour, fade) | 0x2000000);
    half = fade >> 1;
    font_set_tint(menu_gray_color(half));
    draw_spaced_text(layer, left, y - 18, label, 0);
    draw_record_row(layer, -1, 1, x - 130, y, half, entry, entry->time, entry->flags, 1, 1);
}

#include "quick_menu.h"
#include "race_font.h"
#include "gtmain_internal.h"

/* A course name over its Total Time and Lap Time records, on the course-times Records screen. */

#ifdef VERSION_WEST
extern char g_gtmain_str_total_time_2[];
#else
extern char k_gtmain_str_lap_time[];
#endif
int menu_palette_color(int index, int level);
int menu_pulse_channel(int channel, int scale);
struct TimeEntry;
void draw_record_time(int layer, int x, int y, int fade, struct TimeEntry *entry, const char *label, int colour);
int draw_spaced_text(int ot, int x, int y, int text, int spacing);
int font_text_width_spaced(int face, char *text, int spacing);
void font_set_face(int font);
void font_set_mode(int mode);
void font_set_tint(unsigned int rgb);
int find_course_by_name(char *name);
int course_name_by_index(int course_index);

void draw_course_times(int layer, int x, int y, int fade, int course, char *records, int selected)
{
    char *name;
    int half;
    char *record;

    name = k_gtmain_course_name_table[course];
    font_set_mode(2);
    font_set_face(RACE_FONT_12);
    half = fade >> 1;
    if (QUICK_MENU_STATE.kind == 9) {
        name = k_gtmain_hifi_course_name_table[course];
    }
    font_set_tint(menu_palette_color(3, half));
    if (selected) {
        font_set_tint(menu_palette_color(6, menu_pulse_channel(PULSE_CH_R, half)));
    }
    name = strip_arcade_course_prefix(course_name_by_index(find_course_by_name(name)));
    draw_spaced_text(layer, x - (font_text_width_spaced(2, name, 0) >> 1), y + 0x30, (int)name, 0);
    record = records + course * 56;
#ifdef VERSION_WEST
    draw_record_time(layer, x, y + 0x68, fade, record + 0x1c, g_gtmain_str_total_time_2, 4);
    draw_record_time(layer, x, y + 0xb0, fade, record, g_gtmain_str_total_time_2 + 13, 0);
#else
    draw_record_time(layer, x, y + 0x68, fade, record + 0x1c, g_gtmain_str_total_time, 4);
    draw_record_time(layer, x, y + 0xb0, fade, record, k_gtmain_str_lap_time, 0);
#endif
}

/* Draw of the Records screen showing course times: two courses' times over the course grid. */

extern signed char g_gtmain_records_selected_course;

extern int g_gtmain_time_records_table_ptr;
void draw_backdrop(int ot, int x, int y, int alpha);
struct MenuList;
void menu_list_draw(void *out, int ot, struct MenuList *choice, int x, int y, int alpha, int flags);
void *draw_rect_poly(unsigned int *ot, unsigned int *rect, unsigned int color);

int time_records_draw(int layer, int x, int y, int state, int alpha)
{
    PanelSlotLayout layout;
    PanelRect rect;
    int records;
    int idx;

    records = g_gtmain_time_records_table_ptr;
    menu_list_draw(&layout, layer, frontend_grid_state, x + 160, y + 56, alpha, 1);
    idx = layout.id[1];
    if (idx >= 0) {
        draw_course_times(layer, layout.x1, y, layout.alpha[1], idx, records, idx == g_gtmain_records_selected_course);
    }
    idx = layout.id[0];
    draw_course_times(layer, layout.x0, y, layout.alpha[0], idx, records, idx == g_gtmain_records_selected_course);
    rect = ({
        PanelRect r;
        r.x0 = x;
        r.y0 = y + 48;
        r.x1 = x + 319;
        r.y1 = y + 64;
        r;
    });
    draw_rect_poly(layer, &rect, menu_palette_color(5, alpha >> 1));
    draw_backdrop(layer, x, y, alpha);
    return 0;
}

/* Init of the Records screen showing course times: the course grid over the Time Trial or GT HiFi records. */

struct TimeRecordsWork {
    int lead_reserved;
    void *records;
    unsigned char pad[520 - 8];
    struct RecordsTabBarItem items[21];
};
extern char g_gtmain_menu_work_area[];
extern unsigned char g_gtmain_course_time_records_primary[];

int time_records_init(void)
{
    int count = 21;
    int i;
    struct QuickMenuState *state = (struct QuickMenuState *)g_gtmain_quick_menu_state;
    struct TimeRecordsWork *work = (struct TimeRecordsWork *)g_gtmain_menu_work_area;
    struct LicenseRecordsTabBar *menu = &frontend_grid_state;
    work->records = g_gtmain_course_time_records_primary;
    if (state->kind == 9) {
#if defined(VERSION_US) || defined(VERSION_EU)
        count = 3;
#else
        count = 6;
#endif
        work->records = g_gtmain_course_time_records_secondary;
    }
    for (i = 0; i < count; i++) {
        work->items[i].f0 = 3;
    }
    tab_bar_reset((struct TabBarState *)menu);
    menu->items = work->items;
    menu->count = count;
    menu->f1 = state->course;
    menu->f0d = state->course;
    return 0;
}

/* The race quick menus' screen inits, and the menus and screens they run. */
#include "menu.h"
#include "menu_scroll.h"
#include "gt_screen_descriptor.h"
#include "quick_menu.h"
#include "gtmain_internal.h"


static int quick_menu_hifi_init(void)
{
    menu_bgm_play(22);
    g_gtmain_qm_hifi_items[0].flags &= 0x3f;
    g_gtmain_qm_hifi_items[3].flags &= 0x3f;
    if (QUICK_MENU_STATE.can_replay == 0) {
        g_gtmain_qm_hifi_items[0].flags |= 0x40;
        g_gtmain_qm_hifi_items[3].flags |= 0x40;
    }
    scroll_menu_reset_gtmain(&g_gtmain_qm_hifi_menu);
    return 0;
}

static int quick_menu_single_race_init(void)
{
    menu_bgm_play(22);
    g_gtmain_qm_single_race_items[0].flags &= 0x3f;
    g_gtmain_qm_single_race_items[3].flags &= 0x3f;
    if (QUICK_MENU_STATE.can_replay == 0) {
        g_gtmain_qm_single_race_items[0].flags |= 0x40;
        g_gtmain_qm_single_race_items[3].flags |= 0x40;
    }
    scroll_menu_reset_gtmain(&g_gtmain_qm_single_race_menu);
    return 0;
}

static int quick_menu_start_init(void)
{
    menu_bgm_play(22);
    scroll_menu_reset_gtmain(&g_gtmain_qm_start_menu);
    return 0;
}

#if defined(VERSION_US) || defined(VERSION_EU)
int quick_menu_time_attack_init(void)
{
    menu_bgm_play(22);
    g_gtmain_qm_time_attack_items[0].flags &= 0x3f;
    g_gtmain_qm_time_attack_items[4].flags &= 0x3f;
    if (QUICK_MENU_STATE.can_replay == 0) {
        g_gtmain_qm_time_attack_items[0].flags |= 0x40;
        g_gtmain_qm_time_attack_items[4].flags |= 0x40;
    }
    scroll_menu_reset_gtmain(&g_gtmain_qm_time_attack_menu);
    return 0;
}
#else
int quick_menu_time_attack_init(void)
{
    menu_bgm_play(22);
    g_gtmain_qm_time_attack_items[0].flags &= 0x3f;
    g_gtmain_qm_time_attack_items[3].flags &= 0x3f;
    if (QUICK_MENU_STATE.can_replay == 0) {
        g_gtmain_qm_time_attack_items[0].flags |= 0x40;
        g_gtmain_qm_time_attack_items[3].flags |= 0x40;
    }
    scroll_menu_reset_gtmain(&g_gtmain_qm_time_attack_menu);
    return 0;
}
#endif

static int quick_menu_2p_battle_init(void)
{
    menu_bgm_play(22);
    g_gtmain_qm_2p_vs_items[0].flags &= 0x3f;
    g_gtmain_qm_2p_vs_items[2].flags &= 0x3f;
    if (QUICK_MENU_STATE.can_replay == 0) {
        g_gtmain_qm_2p_vs_items[0].flags |= 0x40;
        g_gtmain_qm_2p_vs_items[2].flags |= 0x40;
    }
    scroll_menu_reset_gtmain(&g_gtmain_qm_2p_vs_menu);
    return 0;
}

static int quick_menu_challenge_init(void)
{
    menu_bgm_play(22);
    g_gtmain_qm_challenge_items[0].flags &= 0x3f;
    g_gtmain_qm_challenge_items[3].flags &= 0x3f;
    if (QUICK_MENU_STATE.can_replay == 0) {
        g_gtmain_qm_challenge_items[0].flags |= 0x40;
        g_gtmain_qm_challenge_items[3].flags |= 0x40;
    }
    scroll_menu_reset_gtmain(&g_gtmain_qm_challenge_menu);
    return 0;
}

static int quick_menu_championship_init(void)
{
    struct ScrollMenu *menu;
    int rows;

    menu_bgm_play(22);
    g_gtmain_qm_championship_next_items[0].flags &= 0x3f;
    g_gtmain_qm_championship_next_items[2].flags &= 0x3f;
    g_gtmain_qm_championship_end_items[0].flags &= 0x3f;
    g_gtmain_qm_championship_end_items[1].flags &= 0x3f;
    if (QUICK_MENU_STATE.can_replay == 0) {
        g_gtmain_qm_championship_next_items[0].flags |= 0x40;
        g_gtmain_qm_championship_next_items[2].flags |= 0x40;
        g_gtmain_qm_championship_end_items[0].flags |= 0x40;
        g_gtmain_qm_championship_end_items[1].flags |= 0x40;
    }
    menu = &g_gtmain_qm_championship_menu;
    rows = 3;
    QUICK_MENU_STATE.actions = k_gtmain_qm_championship_end_actions;
    menu->items = g_gtmain_qm_championship_end_items;
    if (QUICK_MENU_STATE.has_next_session != 0) {
        menu->items = g_gtmain_qm_championship_next_items;
        QUICK_MENU_STATE.actions = k_gtmain_qm_championship_next_actions;
    }
    menu->rows = rows;
    menu->count = rows;
    scroll_menu_reset_gtmain(menu);
    return 0;
}

#include <stdio.h>
#include "race_menu_root.h"
#include "quick_menu.h"
#include "gtmain_internal.h"
#include "menu.h"
#include "gt_screen_descriptor.h"
/* The quick menu run before and after a race: sets up its state, runs the screen stack and returns the choice. */

asm("\t.extern\tg_gtmain_quick_menu_state, 20\n");
extern struct GTScreenDescriptor g_gtmain_menu_root_screen_desc;

void race_menu_set_initial_screen(int screen_ptr);
#if defined(VERSION_US) || defined(VERSION_EU)
void xa_init_stream_sector(void);
#else
#endif
void xa_stop(int wait);
#ifdef VERSION_EU
int race_menu_run_loop_eu(void);
#else
int race_menu_run_loop(void);
#endif

int quick_menu_run(struct GTScreenDescriptor *screen, int can_replay, struct ScrollMenu *menu, char *actions, int kind)
{
    QUICK_MENU_STATE.menu = menu;
    QUICK_MENU_STATE.actions = actions;
    QUICK_MENU_STATE.can_replay = can_replay;
    QUICK_MENU_STATE.car_yaw = 0xe00;
    QUICK_MENU_STATE.show_car = 0;
    QUICK_MENU_STATE.kind = kind;
    QUICK_MENU_STATE.course = g_gtmain_course_ranking_idx;
    race_menu_set_initial_screen(screen);
    race_menu_set_root((struct MenuContext *)g_gtmain_menu_root_ctx, &g_gtmain_menu_root_screen_desc);
#if defined(VERSION_US) || defined(VERSION_EU)
    xa_init_stream_sector();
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
    printf("---- quick end ( ret = %d ) -----\n", QUICK_MENU_STATE.result);
    return QUICK_MENU_STATE.result;
}

/* The GT HiFi quick menu. */
extern struct GTScreenDescriptor g_gtmain_qm_gt_hifi_screen;

int quick_menu_gt_hifi(int can_replay)
{
    return quick_menu_run((int)&g_gtmain_qm_gt_hifi_screen, can_replay, (int)&g_gtmain_qm_hifi_menu, (int)k_gtmain_qm_hifi_actions, 9);
}

/* The Arcade HiFi quick menu. */
extern struct GTScreenDescriptor g_gtmain_qm_arcade_hifi_screen;

int quick_menu_arcade_hifi(int can_replay)
{
    return quick_menu_run((int)&g_gtmain_qm_arcade_hifi_screen, can_replay, (int)&g_gtmain_qm_hifi_menu, (int)k_gtmain_qm_hifi_actions, 8);
}

extern char k_gtmain_qm_single_race_actions[];
extern struct GTScreenDescriptor g_gtmain_qm_single_race_screen;

int quick_menu_single_race(int can_replay)
{
    return quick_menu_run((int)&g_gtmain_qm_single_race_screen, can_replay, (int)&g_gtmain_qm_single_race_menu, (int)k_gtmain_qm_single_race_actions, 3);
}

extern struct GTScreenDescriptor g_gtmain_qm_time_attack_screen;

int quick_menu_time_attack(int can_replay)
{
    return quick_menu_run((int)&g_gtmain_qm_time_attack_screen, can_replay, (int)&g_gtmain_qm_time_attack_menu, (int)k_gtmain_qm_time_attack_actions, 4);
}

extern struct GTScreenDescriptor g_gtmain_qm_time_attack_start_screen;

int quick_menu_time_attack_start(void)
{
    return quick_menu_run((int)&g_gtmain_qm_time_attack_start_screen, 0, (int)&g_gtmain_qm_start_menu, (int)k_gtmain_qm_start_actions, 4);
}

extern struct GTScreenDescriptor g_gtmain_qm_time_trial_screen;

int quick_menu_time_trial(int can_replay)
{
    return quick_menu_run((int)&g_gtmain_qm_time_trial_screen, can_replay, (int)&g_gtmain_qm_time_attack_menu, (int)k_gtmain_qm_time_attack_actions, 7);
}

extern struct GTScreenDescriptor g_gtmain_qm_time_trial_start_screen;

int quick_menu_time_trial_start(void)
{
    return quick_menu_run((int)&g_gtmain_qm_time_trial_start_screen, 0, (int)&g_gtmain_qm_start_menu, (int)k_gtmain_qm_start_actions, 7);
}

extern char k_gtmain_qm_2p_battle_actions[];
extern struct GTScreenDescriptor g_gtmain_qm_2p_vs_screen;

int quick_menu_2p_battle(int can_replay)
{
    return quick_menu_run((int)&g_gtmain_qm_2p_vs_screen, can_replay, (int)&g_gtmain_qm_2p_vs_menu, (int)k_gtmain_qm_2p_battle_actions, 5);
}

extern struct GTScreenDescriptor g_gtmain_qm_championship_screen;

int quick_menu_championship(int can_replay, int has_next_session)
{
    *(char *)&g_gtmain_quick_menu_next_session_flag = has_next_session;
    return quick_menu_run((int)&g_gtmain_qm_championship_screen, can_replay, (int)&g_gtmain_qm_championship_menu, 0, 6);
}

extern char k_gtmain_qm_challenge_actions[];
extern struct GTScreenDescriptor g_gtmain_qm_challenge_screen;

int quick_menu_challenge(int can_replay, int kind, int title, int records_title)
{
    ((struct GTScreenDescriptor *)(char *)&g_gtmain_qm_challenge_screen)->title = (char *)title;
    ((struct GTScreenDescriptor *)(char *)&g_gtmain_challenge_records_screen)->title = (char *)records_title;
    return quick_menu_run((int)&g_gtmain_qm_challenge_screen, can_replay, (int)&g_gtmain_qm_challenge_menu, (int)k_gtmain_qm_challenge_actions, kind);
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtmain_str_0_400m_challenge[];
extern char k_gtmain_str_0_400m_records[];
#endif

#ifdef VERSION_US
extern char g_gtmain_us_str_challenge_400m[];

int quick_menu_400m(int can_replay)
{
    return quick_menu_challenge(can_replay, 0, (int)g_gtmain_us_str_challenge_400m, (int)(g_gtmain_us_str_challenge_400m + 66));
}
#elif defined(VERSION_EU)
extern char g_gtmain_eu_str_challenge_400m[];

int quick_menu_400m(int can_replay)
{
    return quick_menu_challenge(can_replay, 0, (int)g_gtmain_eu_str_challenge_400m, (int)(g_gtmain_eu_str_challenge_400m + 66));
}
#else
int quick_menu_400m(int can_replay)
{
    return quick_menu_challenge(can_replay, 0, (int)k_gtmain_str_0_400m_challenge, (int)k_gtmain_str_0_400m_records);
}
#endif

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtmain_str_0_1000m_challenge[];
extern char k_gtmain_str_0_1000m_records[];
#endif

#ifdef VERSION_US
extern char g_gtmain_us_str_challenge_1000m[];

int quick_menu_1000m(int can_replay)
{
    return quick_menu_challenge(can_replay, 1, (int)g_gtmain_us_str_challenge_1000m, (int)(g_gtmain_us_str_challenge_1000m + 68));
}
#else
#ifdef VERSION_EU
extern char g_gtmain_eu_str_challenge_1000m[];

int quick_menu_1000m(int can_replay)
{
    return quick_menu_challenge(can_replay, 1, (int)g_gtmain_eu_str_challenge_1000m, (int)(g_gtmain_eu_str_challenge_1000m + 68));
}
#else
int quick_menu_1000m(int can_replay)
{
    return quick_menu_challenge(can_replay, 1, (int)k_gtmain_str_0_1000m_challenge, (int)k_gtmain_str_0_1000m_records);
}
#endif
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
#ifdef VERSION_US
extern char g_gtmain_str_challenge_max_speed_or_eu_rpm[];
#else
extern char g_gtmain_eu_str_challenge_max_speed[];
#endif
#else
extern char g_gtmain_max_speed_challenge_str[];
extern char k_gtmain_str_max_speed_records[];
#endif

int max_speed_menu(int can_replay)
{
#if defined(VERSION_US) || defined(VERSION_EU)
#ifdef VERSION_US
    return quick_menu_challenge(can_replay, 2, (int)g_gtmain_str_challenge_max_speed_or_eu_rpm, (int)(g_gtmain_str_challenge_max_speed_or_eu_rpm + 70));
#else
    return quick_menu_challenge(can_replay, 2, (int)g_gtmain_eu_str_challenge_max_speed, (int)(g_gtmain_eu_str_challenge_max_speed + 70));
#endif
#else
    return quick_menu_challenge(can_replay, 2, (int)g_gtmain_max_speed_challenge_str, (int)k_gtmain_str_max_speed_records);
#endif
}
