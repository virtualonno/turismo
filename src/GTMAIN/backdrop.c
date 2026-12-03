#include "gtmain_internal.h"
#include "scroll_menu.h"
#include "menu_scroll.h"
#include "menu_input.h"
#include "time_record.h"
#include "screen_rect.h"
#include "race_font.h"

void draw_backdrop(int ot, int x, int y, int alpha)
{
    draw_vertical_gradient(ot + 0x3e80, x, y, 320, 240, alpha, 0, 32, 64, 32, 16, 16);
}

/* Course ranking screen: tab and list input. */

int tab_bar_input(char *, unsigned short *);

int course_ranking_update(void)
{
    struct InputState *input = (struct InputState *)g_gtmain_menu_runner_ptr;
    int ret = 0;
    menu_bgm_poll();
    if (input->active != 0) {
        int choice;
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

char *strip_arcade_course_prefix(char *name);
int menu_palette_color_gtmain();
int menu_pulse_channel_gtmain(int channel, int scale);
int draw_spaced_text();
int font_text_width_spaced_gtos_us();
int draw_record_row(void *ot, int rank, int maximum, int x, int y, int intensity, char *name, int speed, int car, int flags, int fullHeight);
int font_set_face();
void font_set_mode();
int font_set_tint();
int find_course_by_name(char *name);
int course_name_by_index();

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
    font_set_tint(menu_palette_color_gtmain(3, bright >> 1));
    if (highlight != 0) {
        font_set_tint(menu_palette_color_gtmain(6, menu_pulse_channel_gtmain(PULSE_CH_R, bright >> 1)));
    }
    font_set_face(RACE_FONT_12);
    title = strip_arcade_course_prefix(course_name_by_index(find_course_by_name(courses[course])));
    draw_spaced_text(ot, x - (font_text_width_spaced_gtos_us(2, title, 0) >> 1), y + 0x30, title, 0);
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
void menu_list_draw(struct ChoiceDraw *out, int ot, struct MenuList *choice, int x, int y, int alpha, int flags);
void scroll_menu_draw(void *, void *, int, int, int, int, int, void *);
void *draw_rect_poly(unsigned int *, unsigned int *, unsigned int);

int course_ranking_draw(void *ot, int x, int y, int fb_y, int alpha)
{
    struct CourseRankingTabState tab;
    unsigned char buf[152];
    ScreenRect r;
    char *base;
    void *info;
    int idx;
    if (g_gtmain_quick_menu_kind == 8) {
        base = g_gtmain_sim_time_attack_rankings;
        info = &k_gtmain_ranking_hifi_course_names;
    } else {
        base = g_gtmain_arcade_time_attack_rankings;
        info = &k_gtmain_ranking_course_names;
    }
    menu_list_draw(&tab, ot, &g_gtmain_records_course_grid_state, x + 160, y + 56, alpha, 1);
    idx = tab.f1;
    if (idx >= 0) {
        scroll_menu_draw(ot, &g_gtos_frontend_scroll_state, tab.f6, y + 76, fb_y, tab.fb, 1, buf);
        draw_course_ranking(ot, tab.f6, y, tab.fb, idx, buf, base + idx * 180 + 20, info, idx == g_gtmain_records_selected_course);
    }
    idx = tab.f0;
    scroll_menu_draw(ot, &g_gtos_frontend_scroll_state, tab.f2, y + 76, fb_y, tab.fa, 1, buf);
    draw_course_ranking(ot, tab.f2, y, tab.fa, idx, buf, base + idx * 180 + 20, info, idx == g_gtmain_records_selected_course);
    r = screen_rect_make(x, y + 48, x + 319, y + 64);
    draw_rect_poly((unsigned int *)ot, (unsigned int *)&r, menu_palette_color_gtmain(5, alpha >> 1));
    draw_backdrop(ot, x, y, alpha);
    return 0;
}
