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
