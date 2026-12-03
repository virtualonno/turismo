/* Tune part list screen: input, measuring one more listed part's dyno curve each frame. */
#include "menu_scroll.h"
#include "tune_part_list.h"
#include "gtmain_internal.h"
struct CarParts {
    unsigned char data[96];
};
extern struct TunePartList g_gtmain_menu_work_area;
extern struct CarParts *g_gtmain_tune_car_record_ptr;
extern unsigned char g_gtmain_tune_part_category_id;
extern unsigned char g_gtmain_car_specs[];
struct TunePartListMenu;
extern struct TunePartListMenu g_gtmain_tune_part_list_menu;
void menu_bgm_poll(void);
void set_car_part(int, int);
void setup_apply_part_defaults(int);
void rebuild_player_car_spec(void);
int car_measure_dyno(void *spec, void *chart, struct DynoCurve *curve);
void dyno_bounds_update(void *, void *, void *);
void menu_set_fade_speed(int);
void menu_play_sfx_gtmain(int);

int tune_part_list_input(void)
{
    struct CarParts saved;
    struct PadInput *input = g_gtmain_menu_runner_ptr;
    struct TunePartList *list;
    int idx;
    int ret;

    menu_bgm_poll();
    list = &g_gtmain_menu_work_area;
    idx = list->pending;
    ret = 0;
    if (idx >= 0) {
        if (list->measured[idx] != 0) {
            unsigned char *category;
            struct DynoCurve *curve;
            char *engine;
            saved = *g_gtmain_tune_car_record_ptr;
            category = &g_gtmain_tune_part_category_id;
            set_car_part(*category, g_gtmain_tune_part_rows[idx].part);
            setup_apply_part_defaults(*category);
            rebuild_player_car_spec();
            engine = list->part_engine[idx];
            curve = &list->part_curve[idx];
            car_measure_dyno(g_gtmain_car_specs, engine, curve);
            dyno_bounds_update(&list->dyno, engine, curve);
            *g_gtmain_tune_car_record_ptr = saved;
            rebuild_player_car_spec();
        }
        idx++;
        if (idx >= list->count) {
            idx = -1;
        }
        list->pending = idx;
    }
    if (input->valid != 0) {
        int sel;
        menu_set_fade_speed(1);
        sel = scroll_menu_input((struct ScrollMenu *)&g_gtmain_tune_part_list_menu, input->pad + 1);
        if (sel == -2) {
            menu_play_sfx_gtmain(2);
            ret = 1;
        } else if (sel != -1) {
            unsigned char *category = &g_gtmain_tune_part_category_id;
            set_car_part(*category, g_gtmain_tune_part_rows[sel].part);
            ret = 1;
            setup_apply_part_defaults(*category);
            rebuild_player_car_spec();
            menu_play_sfx_gtmain(4);
        }
    }
    return ret;
}
