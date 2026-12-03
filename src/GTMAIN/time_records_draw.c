#include "gtmain_internal.h"
#include "quick_menu.h"
/* Draw of the Records screen showing course times: two courses' times over the course grid. */

extern char g_gtmain_records_selected_course;



extern int g_gtmain_time_records_table_ptr;
int menu_palette_color_gtmain();
void draw_backdrop();
void menu_list_draw();
int draw_rect_poly();

int time_records_draw(int layer, int x, int y, int state, int alpha)
{
    PanelSlotLayout layout;
    PanelRect rect;
    int records;
    int idx;

    records = g_gtmain_time_records_table_ptr;
    menu_list_draw(&layout, layer, g_gtmain_records_course_grid_state, x + 160, y + 56, alpha, 1);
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
    draw_rect_poly(layer, &rect, menu_palette_color_gtmain(5, alpha >> 1));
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
struct TimeRecordsGridMenu {
    unsigned char count;
    unsigned char f1;
    unsigned char pad[6];
    struct RecordsTabBarItem *items;
    unsigned char f0c;
    unsigned char f0d;
};
extern struct TimeRecordsWork g_gtmain_menu_work_area;
extern unsigned char g_gtmain_course_time_records_primary[];

int time_records_init(void)
{
    int count = 21;
    int i;
    struct QuickMenuState *state = &g_gtmain_quick_menu_state;
    struct TimeRecordsWork *work = &g_gtmain_menu_work_area;
    struct TimeRecordsGridMenu *menu = &g_gtmain_records_course_grid_state;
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
    tab_bar_reset((struct MenuState *)menu);
    menu->items = work->items;
    menu->count = count;
    menu->f1 = state->course;
    menu->f0d = state->course;
    return 0;
}
