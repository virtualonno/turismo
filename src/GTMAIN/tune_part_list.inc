#include <sys/types.h>
#include <stdio.h>
#include "car_setup.h"
#include "gear_chart.h"
#include "gt_crt.h"
#include "menu_scroll.h"
#include "part_table.h"
#include "race_font.h"
#include "scroll_menu.h"
#include "tune_part_list.h"
#include "tune_setting.h"
#include "gtmain_internal.h"

/* Change parts screen: entry, resetting both part cursors and leaving part picking. */
struct TuneCursorHeader;
int change_parts_init(void)
{
    printf("change parts init\n");
    tune_icon_menu_reset((struct TuneIconScrollMenu *)&g_gtmain_change_parts_group_cursor);
    tune_icon_menu_reset((struct TuneIconScrollMenu *)&tune_viewport_cursor);
    *(char *)&g_gtmain_tune_submenu_state = 0;
    return 0;
}

/* Tune part list screen: input, measuring one more listed part's dyno curve each frame. */
struct CarParts {
    unsigned char data[96];
};
extern char g_gtmain_menu_work_area[];
extern struct CarParts *g_gtmain_tune_car_record_ptr;
extern unsigned char g_gtmain_tune_part_category_id;
extern unsigned char g_gtmain_car_specs[];
struct TunePartListMenu;
extern struct TunePartListMenu g_gtmain_tune_part_list_menu;
void menu_bgm_poll(void);
void set_car_part(int category, int part);
void setup_apply_part_defaults(int part_id);
void rebuild_player_car_spec(void);
int car_measure_dyno(void *spec, void *chart, struct DynoCurve *curve);
struct DynoData;
struct DynoCurve;
void dyno_bounds_update(struct DynoData *, GearChart *, struct DynoCurve *);
void menu_set_fade_speed(int value);
void menu_play_sfx(int sfx_id);

int tune_part_list_input(void)
{
    struct CarParts saved;
    struct PadInput *input = g_gtmain_menu_runner_ptr;
    struct TunePartList *list;
    int idx;
    int ret;

    menu_bgm_poll();
    list = (struct TunePartList *)g_gtmain_menu_work_area;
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
            menu_play_sfx(2);
            ret = 1;
        } else if (sel != -1) {
            unsigned char *category = &g_gtmain_tune_part_category_id;
            set_car_part(*category, g_gtmain_tune_part_rows[sel].part);
            ret = 1;
            setup_apply_part_defaults(*category);
            rebuild_player_car_spec();
            menu_play_sfx(4);
        }
    }
    return ret;
}

/* Tune part list: one tire row's compounds, "Normal" or front and rear "Soft"/"Hard" (flags 4, 2, 1). */

extern char k_gt_tune_lbl_normal[];
extern char k_gtmain_tire_fmt_front[];
extern char k_gtmain_tire_fmt_rear[];
extern char k_gt_tune_lbl_soft[];
extern char k_gt_tune_lbl_hard[];

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_loc_string_block[];
#endif

void tire_compound_draw(int ot, int x, int y, int flags)
{
    char buf[16];
    char *s;
#if defined(VERSION_US) || defined(VERSION_EU)

    if (flags & 4) {
        s = g_gtmain_loc_string_block + 0xfd5;
        font_print_string(ot, x - font_string_width(2, s), y, s);
        return;
    }
    s = g_gtmain_loc_string_block + 0x10a0;
    if (!(flags & 1)) {
        s = g_gtmain_loc_string_block + 0x10af;
    }
    crt_sprintf_gtos_alias(buf, g_gtmain_loc_string_block + 0xfe3, s);
    font_print_string(ot, x - 24, y, buf);
    s = g_gtmain_loc_string_block + 0x10a0;
    if (!(flags & 2)) {
        s = g_gtmain_loc_string_block + 0x10af;
    }
    crt_sprintf_gtos_alias(buf, g_gtmain_loc_string_block + 0xfdd, s);
    font_print_string(ot, x - 120, y, buf);
#else
    char *soft;

    if (flags & 4) {
        s = k_gt_tune_lbl_normal;
        font_print_string(ot, x - font_string_width(2, s), y, s);
        return;
    }
    soft = k_gt_tune_lbl_soft;
    s = soft;
    if (!(flags & 1)) {
        s = k_gt_tune_lbl_hard;
    }
    crt_sprintf_gtos_alias(buf, k_gtmain_tire_fmt_rear, s);
    font_print_string(ot, x - 48, y, buf);
    s = soft;
    if (!(flags & 2)) {
        s = k_gt_tune_lbl_hard;
    }
    crt_sprintf_gtos_alias(buf, k_gtmain_tire_fmt_front, s);
    font_print_string(ot, x - 112, y, buf);
#endif
}

/* Tune part list screen: draws the part menu with the tire compounds or the dyno chart beside it. */

/* What the menu draw leaves for each row it drew. */
struct MenuRowLayout {
    char before_shade_padding[26];
    unsigned char shade[9];
    char before_row_y_padding[63];
    short y[9];
    char tail_padding[36];
};

extern TuneMenuSpriteInfo g_gtmain_tune_part_preview_sprites[];
extern struct PartLabel g_gtmain_tune_tire_options[];

int menu_gray_color(int level);
void scroll_menu_draw(int ot, void *m, int x, int y, int state, int bright, int record_layout, void *layout);
void font_set_face(int font);
void font_set_tint(unsigned int rgb);
void *add_tpage_prim(unsigned int *ot, unsigned short tpage);
void *add_sprite_prim(unsigned int *ot, unsigned int xy0, unsigned int uv0, unsigned int wh, unsigned int rgb0);

#if defined(VERSION_US) || defined(VERSION_EU)
#define LIST_X      160
#define LIST_X_DYNO 120
#else
#define LIST_X      152
#define LIST_X_DYNO 100
#endif

int tune_part_list_draw(int ot, int x, int y, int fb_y, int shade)
{
    struct MenuRowLayout rows;
    struct TunePartList *list;
    int list_x;
    int h;
    int dy;
    int list_y;
    int sprite_shade;
    int i;
    int idx;
    int is_base;
    int c;
    TuneMenuSpriteInfo *sp;

    list_x = x + LIST_X;
    sprite_shade = shade >> 1;
    list = (struct TunePartList *)g_gtmain_menu_work_area;
    h = scroll_menu_height((struct ScrollMenu *)&g_gtmain_tune_part_list_menu);
    if (g_gtmain_tune_part_category_id == PART_TABLE_NA_TUNE || g_gtmain_tune_part_category_id == PART_TABLE_TURBO) {
        list_x = x + LIST_X_DYNO;
        dy = h - 126;
        list_y = y - dy;
    } else {
        dy = (h >> 1) - 112;
        list_y = y - dy;
    }
    scroll_menu_draw((int)ot, &g_gtmain_tune_part_list_menu, list_x, list_y, fb_y, shade, 1, &rows);
    switch (g_gtmain_tune_part_category_id) {
    case PART_TABLE_TIRES:
        font_set_face(RACE_FONT_12);
        for (i = 0; i < 9; i++) {
            font_set_tint(menu_gray_color(rows.shade[i]));
            tire_compound_draw(ot, x + 152, rows.y[i], ((struct ScrollMenuItem *)g_gtmain_tune_tire_options)[i].param);
        }
        break;
    case PART_TABLE_NA_TUNE:
        sprite_shade = 0;
    case PART_TABLE_TURBO:
        sprite_shade >>= 2;
        if (list->pending < 0) {
            idx = ((struct ScrollMenu *)&g_gtmain_tune_part_list_menu)->selected;
            is_base = (list->measured[idx] == 0);
            list->dyno.curve = list->base_curve;
            dyno_chart_draw(ot, x + 176, y + 80, shade, &list->dyno, shade >> 2,
                          x + 140, y + 138, x + 140, y + 166, 1, is_base);
            if (!is_base) {
                list->dyno.curve = list->part_curve[idx];
                dyno_chart_draw(ot, x + 176, y + 80, shade, &list->dyno, shade,
                              x + 140, y + 138, x + 140, y + 166, 0, 1);
            }
        }
        break;
    }
    c = sprite_shade & 0xff;
    sp = &g_gtmain_tune_part_preview_sprites[g_gtmain_tune_part_preview_style[0]];
    add_sprite_prim(ot, ((x + 180) & 0xffff) | ((y + 80) << 16),
                  sp->wc, sp->w8, c | (c << 8) | (c << 16) | 0x03000000);
    add_tpage_prim((unsigned int *)ot, (signed char)(sp->f1 | 0x20) | 0x200);
    tune_help_text_draw(ot, g_gtmain_tune_part_desc_ptrs[((struct ScrollMenu *)&g_gtmain_tune_part_list_menu)->selected], x, y, shade);
    return 0;
}
#undef LIST_X
#undef LIST_X_DYNO

/* Tune part list screen entry: on the dyno screens, the chart starts from the
 * car's own curve and every listed part not flagged 0x40 is queued to measure. */

#if defined(VERSION_US)
#define g_gtmain_tune_part_category_id g_gtmain_us_tune_category_idx
#define g_gtmain_car_specs g_gtmain_us_car_specs
#define g_gtmain_menu_work_area g_gtmain_us_menu_work_area
#elif defined(VERSION_EU)
#define g_gtmain_tune_part_category_id g_gtmain_eu_tune_category_idx
#define g_gtmain_car_specs g_gtmain_eu_car_specs
#define g_gtmain_menu_work_area g_gtmain_eu_menu_work_area
#endif

#define STR(x) #x
#define XSTR(x) STR(x)
/* kept: the plain form compiles differently */
asm(".extern " XSTR(g_gtmain_menu_work_area) ", 1644");

extern unsigned char g_gtmain_tune_part_category_id;
extern unsigned char g_gtmain_car_specs[];
extern char g_gtmain_menu_work_area[];
void scroll_menu_reset_gtmain(struct ScrollMenu *menu);
struct DynoCurve;
struct DynoData;
void dyno_bounds_reset(struct DynoData *dyno);
int tune_part_list_init(void)
{
    struct TunePartList *list;
    int i;
    int n;

    list = (struct TunePartList *)g_gtmain_menu_work_area;
    if (g_gtmain_tune_part_category_id == 27 || g_gtmain_tune_part_category_id == 35) {
        n = ((struct ScrollMenu *)&g_gtmain_tune_part_list_menu)->count;
        ((struct TunePartList *)g_gtmain_menu_work_area)->count = n;
        for (i = 0; i < n; i++) {
            list->measured[i] = 0;
            if (!((*(&((struct ScrollMenu *)&g_gtmain_tune_part_list_menu)->items))[i].flags & 0x40)) {
                list->measured[i] = 1;
            }
        }
        list->pending = 0;
        dyno_bounds_reset(&list->dyno);
        car_measure_dyno(g_gtmain_car_specs, list->base_engine, &list->base_curve);
        dyno_bounds_update(&list->dyno, list->base_engine, &list->base_curve);
    } else {
        list->pending = -1;
    }
    scroll_menu_reset_gtmain(&g_gtmain_tune_part_list_menu);
    return 0;
}
