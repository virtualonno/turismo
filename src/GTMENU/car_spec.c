#include "car_db.h"
#include "car_list.h"
#include "font_glyph.h"
#include "gt_crt.h"
#include "menu_box.h"
#include "menu_event.h"
#include "page_draw.h"
#include "rotary_car.h"
#include "screen_rect.h"
#include "gtmenu_internal.h"

void page_open_carinfo(int page_id);

/* Car-spec page: close it, restoring the previous handler, and return to its page. */
void car_spec_close(void)
{
    int prev_handler;
    int v2;

    prev_handler = g_gtmenu_car_spec_prev_handler;
    v2 = car_spec_return_page;
    g_gtmenu_active_event_handler = prev_handler;
    page_open_carinfo(v2);
}

void menu_default_event(MenuEvent *event);

void car_spec_restore_default_event(void)
{
    g_gtmenu_active_event_handler = (int)menu_default_event;
}

/* Rotor count of a car from the first four letters of its code; 0 for a piston engine. */

extern RotaryCar g_gtmenu_rotary_car_table[];

int rotor_count(char *car_code)
{
    char buf[8];
    int ret;
    RotaryCar *e;

    ret = 0;
    e = g_gtmenu_rotary_car_table;
    if (car_code == 0) {
        return 0;
    }
    crt_strcpy(buf, car_code);
    buf[4] = 0;
    while (e->code != 0 && ret == 0) {
        if (strcmp(buf, e->code) == 0) {
            ret = e->rotors;
        }
        e++;
    }
    return ret;
}

const char g_f67c_car_10[8] = "a-a7";
const char g_f67c_car_9[8] = "afn7";
const char g_f67c_car_8[8] = "afc7";
const char g_f67c_car_7[8] = "afr7";
const char g_f67c_car_6[8] = "afa7";
const char g_f67c_car_5[8] = "afx7";
const char g_f67c_car_4[8] = "afb7";
const char g_f67c_car_3[8] = "afd7";
const char g_f67c_car_2[8] = "afo7";
const char g_f67c_car_1[8] = "acoe";
const char g_f67c_car_0[8] = "acos";

char *part_format_name(CarListItem *part, int short_only);
void menu_font_select(int id);
void menu_font_set_color(int color);
void menu_font_draw_text(int ot, int x, int y, char *str_in);
int get_front_ot(void);
#if !defined(VERSION_US) && !defined(VERSION_EU)
int crt_sprintf_gtos_alias(char *buf, const char *fmt, ...);
#endif

struct FittedPartQuery {
    int f0;
    char before_kind_padding[5];
    char kind;
    short idx;
    char padc[12];
};

#ifdef VERSION_EU
#define PART_LIST_Y 116
#else
#define PART_LIST_Y 100
#endif

void car_spec_draw_fitted_parts(unsigned short *car)
{
    int ot = get_front_ot();
    int x;
    short y;
    char buf[64];
    struct FittedPartQuery q;
#if !defined(VERSION_US) && !defined(VERSION_EU)
    char s_brake[] = "\203u\203\214\201[\203L";
    char s_na[] = "NA\203`\203\205\201[\203\223";
    char s_clutch[] = "\203N\203\211\203b\203`";
    char s_mission[] = "\203~\203b\203V\203\207\203\223";
    char s_flywheel[] = "\203t\203\211\203C\203z\203C\201[\203\213";
    char s_turbine[] = "\203^\201[\203r\203\223\203L\203b\203g";
    char s_susp[] = "\203T\203X\203y\203\223\203V\203\207\203\223\203L\203b\203g";
    char s_stab[] = "\203X\203^\203r\203\211\203C\203U\201[";
    char s_front[] = "\203t\203\215\203\223\203g";
    char s_rear[] = "\203\212\203A";
    char s_tire[] = "\203^\203C\203\204";
#endif

    menu_font_set_color(0x7f7f7f);
    menu_font_select(MENU_FONT_16);
    x = 100;
    y = PART_LIST_Y;
    if (car[0x1a / 2] != 0) {
        q.kind = 0x1a;
        q.idx = car[0x1a / 2] - 1;
        menu_font_draw_text(ot, x, y, part_format_name(&q, 1));
        y += 20;
    }
    if (car[0x06 / 2] != 0) {
        q.kind = 0x10;
        q.idx = car[0x06 / 2] - 1;
#if defined(VERSION_US) || defined(VERSION_EU)
        crt_strcpy(buf, part_format_name(&q, 1));
#else
        crt_sprintf_gtos_alias(buf, "%s%s", part_format_name(&q, 1), s_brake);
#endif
        menu_font_draw_text(ot, x, y, buf);
        y += 20;
    }
    if (car[0x08 / 2] != 0) {
        q.kind = 0x11;
        q.idx = car[0x08 / 2] - 1;
        menu_font_draw_text(ot, x, y, part_format_name(&q, 1));
        y += 20;
    }
    if (car[0x0e / 2] != 0) {
        q.kind = 0x14;
        q.idx = car[0x0e / 2] - 1;
        menu_font_draw_text(ot, x, y, part_format_name(&q, 1));
        y += 20;
    }
    if (car[0x1e / 2] != 0) {
        q.kind = 0x1c;
        q.idx = car[0x1e / 2] - 1;
        menu_font_draw_text(ot, x, y, part_format_name(&q, 1));
        y += 20;
    }
    if (car[0x04 / 2] != 0) {
        q.kind = 0x0f;
        q.idx = car[0x04 / 2] - 1;
        menu_font_draw_text(ot, x, y, part_format_name(&q, 1));
        y += 20;
    }
    if (car[0x1c / 2] != 0) {
        q.kind = 0x1b;
        q.idx = car[0x1c / 2] - 1;
#if defined(VERSION_US) || defined(VERSION_EU)
        crt_strcpy(buf, part_format_name(&q, 1));
#else
        crt_sprintf_gtos_alias(buf, "%s%s", part_format_name(&q, 1), s_na);
#endif
        menu_font_draw_text(ot, x, y, buf);
        y += 20;
    }
    if (car[0x10 / 2] != 0) {
        q.kind = 0x15;
        q.idx = car[0x10 / 2] - 1;
        menu_font_draw_text(ot, x, y, part_format_name(&q, 1));
        y += 20;
    }
    if (car[0x14 / 2] != 0) {
        q.kind = 0x17;
        q.idx = car[0x14 / 2] - 1;
#if defined(VERSION_US) || defined(VERSION_EU)
        crt_strcpy(buf, part_format_name(&q, 1));
#else
        crt_sprintf_gtos_alias(buf, "%s%s", part_format_name(&q, 1), s_mission);
#endif
        menu_font_draw_text(ot, x, y, buf);
        y += 20;
    }
    if (car[0x0a / 2] != 0) {
        q.kind = 0x12;
        q.idx = car[0x0a / 2] - 1;
#if defined(VERSION_US) || defined(VERSION_EU)
        crt_strcpy(buf, part_format_name(&q, 1));
#else
        crt_sprintf_gtos_alias(buf, "%s%s", part_format_name(&q, 1), s_clutch);
#endif
        menu_font_draw_text(ot, x, y, buf);
        y += 20;
    }
    if (car[0x12 / 2] != 0) {
        q.kind = 0x16;
        q.idx = car[0x12 / 2] - 1;
#if defined(VERSION_US) || defined(VERSION_EU)
        crt_strcpy(buf, part_format_name(&q, 1));
#else
        crt_sprintf_gtos_alias(buf, "%s%s", part_format_name(&q, 1), s_flywheel);
#endif
        menu_font_draw_text(ot, x, y, buf);
        y += 20;
    }
    if (car[0x20 / 2] != 0) {
        q.kind = 0x1d;
        q.idx = car[0x20 / 2] - 1;
        menu_font_draw_text(ot, x, y, part_format_name(&q, 1));
        y += 20;
    }
    if (car[0x16 / 2] != 0) {
        q.kind = 0x18;
        q.idx = car[0x16 / 2] - 1;
        menu_font_draw_text(ot, x, y, part_format_name(&q, 1));
        y += 20;
    }
    if (car[0x2c / 2] != 0) {
        q.kind = 0x23;
        q.idx = car[0x2c / 2] - 1;
#if defined(VERSION_US) || defined(VERSION_EU)
        crt_strcpy(buf, part_format_name(&q, 1));
#else
        crt_sprintf_gtos_alias(buf, "%s%s", s_turbine, part_format_name(&q, 1));
#endif
        menu_font_draw_text(ot, x, y, buf);
        y += 20;
    }
    if (car[0x28 / 2] != 0) {
        q.kind = 0x21;
        q.idx = car[0x28 / 2] - 1;
#if defined(VERSION_US) || defined(VERSION_EU)
        crt_strcpy(buf, part_format_name(&q, 1));
#else
        crt_sprintf_gtos_alias(buf, "%s%s", part_format_name(&q, 1), s_susp);
#endif
        menu_font_draw_text(ot, x, y, buf);
        y += 20;
    }
    if (y > 320) {
        x = 328;
        y = PART_LIST_Y;
    }
    if (car[0x24 / 2] != 0) {
        q.kind = 0x1f;
        q.idx = car[0x24 / 2] - 1;
#if defined(VERSION_US) || defined(VERSION_EU)
        crt_strcpy(buf, part_format_name(&q, 1));
#else
        crt_sprintf_gtos_alias(buf, "%s%s%s%s", s_front, s_stab, ": ", part_format_name(&q, 1));
#endif
        menu_font_draw_text(ot, x, y, buf);
        y += 20;
    }
    if (car[0x26 / 2] != 0) {
        q.kind = 0x20;
        q.idx = car[0x26 / 2] - 1;
#if defined(VERSION_US) || defined(VERSION_EU)
        crt_strcpy(buf, part_format_name(&q, 1));
#else
        crt_sprintf_gtos_alias(buf, "%s%s%s%s", s_rear, s_stab, ": ", part_format_name(&q, 1));
#endif
        menu_font_draw_text(ot, x, y, buf);
        y += 20;
    }
    if (y > 320) {
        x = 328;
        y = PART_LIST_Y;
    }
    if (car[0x2a / 2] != 0) {
        q.kind = 0x22;
        q.idx = car[0x2a / 2] - 1;
#if defined(VERSION_US) || defined(VERSION_EU)
        crt_strcpy(buf, part_format_name(&q, 1));
#else
        crt_sprintf_gtos_alias(buf, "%s%s%s", s_tire, ": ", part_format_name(&q, 1));
#endif
        menu_font_draw_text(ot, x, y, buf);
        y += 20;
    }
    if (car[0x18 / 2] != 0) {
        q.kind = 0x19;
        q.idx = car[0x18 / 2] - 1;
        menu_font_draw_text(ot, x, y, part_format_name(&q, 1));
    }
}

/* Car-spec page, specs view: a ruled table of the car's dimensions, mass, output, torque,
   suspension, tyres and engine, with the row labels on the left. */

/* The tuned car's spec record (build_tuned_car_spec, 0x182 bytes): lengths in mm, mass in kg.
   A tyre is shown as width/aspect rim, width = tire_width * 10 + 5 mm and aspect =
   tire_aspect * 5; [0] is the front, [1] the rear. */
typedef struct {
    unsigned char before_width_padding[12];
    short width;
    short height;
    short wheelbase;
    unsigned char before_tread_padding[2];
    short tread_front;
    short tread_rear;
    unsigned char before_mass_padding[66];
    short mass;
    unsigned char pad5C[10];
    unsigned char tire_rim[2];
    unsigned char tire_width[2];
    unsigned char tire_aspect[2];
    unsigned char pad6C[278];
} TunedCarSpec;

void *draw_rect_outline(void *ot, const void *rect, unsigned int color);

#if defined(VERSION_US) || defined(VERSION_EU)
extern char *k_gtmenu_aspiration_names[];
extern char *k_gtmenu_engine_layout_names[];
extern char *k_gtmenu_valvetrain_names[];
extern char *k_gtmenu_suspension_names[];
extern char *k_gtmenu_unit_cc_ptr;
extern char *k_gtmenu_unit_cuin_ptr;
extern char *k_gtmenu_unit_kgm_ptr;
extern char *k_gtmenu_unit_lbft_ptr;
extern char *k_gtmenu_unit_mm_ptr;
extern char *k_gtmenu_unit_in_ptr;
extern char g_gtmenu_loc_spec_labels[];
int convert_ps_to_hp(int);
int convert_torque_units(int);
int convert_weight_units(int);
int convert_length_units(int);
int convert_displacement_units(int);
#endif

#ifdef VERSION_EU
#define SPEC_Y_OFFSET 16
#else
#define SPEC_Y_OFFSET 0
#endif

#define MENU_BOX(l, t, r, b) ({ struct MenuBounds _box; _box.left = (l); _box.top = (t); _box.right = (r); _box.bottom = (b); _box; })

void car_spec_draw_specs(unsigned short *car_record, CarDbEntry *car)
{
    int ot;
    TunedCarSpec *spec;
#if !defined(VERSION_US) && !defined(VERSION_EU)
    struct CarDb *db;
#endif
    int rotors;
#if defined(VERSION_US) || defined(VERSION_EU)
    int y_offset;
    const char *u_hp;
    const char *u_wt;
    const char *u_disp;
    const char *u_trq;
    const char *u_len;
#endif
    char buf[256];
    struct MenuBounds rect;
    int i;
    short x;
    short y;

    ot = get_front_ot();
    spec = (TunedCarSpec *)g_gtmenu_car_spec_record;
#if defined(VERSION_US) || defined(VERSION_EU)
    car_db_get_table(13);
#else
    db = car_db_get_table(13);
#endif
    rotors = rotor_count(car->code);

#if defined(VERSION_US) || defined(VERSION_EU)
    y_offset = SPEC_Y_OFFSET;
    {
        int imperial = (*(unsigned char *)&g_gtmenu_lang_unit_mode == 0);
        if (imperial) {
            u_hp = g_gtmenu_loc_spec_labels + 0x79C;
            u_wt = k_gtmenu_unit_lb_ptr;
            u_len = k_gtmenu_unit_in_ptr;
            u_trq = k_gtmenu_unit_lbft_ptr;
            u_disp = k_gtmenu_unit_cuin_ptr;
        } else {
            u_hp = g_gtmenu_loc_spec_labels + 0x79C;
            u_wt = k_gtmenu_unit_kg_ptr;
            u_len = k_gtmenu_unit_mm_ptr;
            u_trq = k_gtmenu_unit_kgm_ptr;
            u_disp = k_gtmenu_unit_cc_ptr;
        }
    }

    rect = MENU_BOX(96, 58 + y_offset, 495, 379 + y_offset);
    draw_rect_outline((void *)ot, &rect, 0x8080);

    rect = MENU_BOX(95, 57 + y_offset, 496, 380 + y_offset);
    draw_rect_outline((void *)ot, &rect, 0x8080);

    rect = MENU_BOX(265, 57 + y_offset, 266, 380 + y_offset);
    draw_rect_outline((void *)ot, &rect, 0x8080);

    y = 58 + y_offset;
    x = 96;
    for (i = 1; i < 16; i++) {
        rect = MENU_BOX(x, y + i * 20, x + 399, y + i * 20 + 1);
        draw_rect_outline((void *)ot, &rect, 0x8080);
    }

    menu_font_set_color(0x7f7f7f);
    menu_font_select(MENU_FONT_16);

    x = 100;
    y = 60;
    menu_font_draw_text(ot, x, (short)(y + y_offset), g_gtmenu_loc_spec_labels); y += 20;
    menu_font_draw_text(ot, x, (short)(y + y_offset), g_gtmenu_loc_spec_labels + 0x0A); y += 20;
    menu_font_draw_text(ot, x, (short)(y + y_offset), g_gtmenu_loc_spec_labels + 0x14); y += 20;
    menu_font_draw_text(ot, x, (short)(y + y_offset), g_gtmenu_loc_spec_labels + 0x1C); y += 20;
    menu_font_draw_text(ot, x, (short)(y + y_offset), g_gtmenu_loc_spec_labels + 0x2B); y += 20;
    menu_font_draw_text(ot, x, (short)(y + y_offset), g_gtmenu_loc_spec_labels + 0x3C); y += 20;
    menu_font_draw_text(ot, x, (short)(y + y_offset), g_gtmenu_loc_spec_labels + 0x48); y += 20;
    menu_font_draw_text(ot, x, (short)(y + y_offset), g_gtmenu_loc_spec_labels + 0x54); y += 20;
    menu_font_draw_text(ot, x, (short)(y + y_offset), g_gtmenu_loc_spec_labels + 0x5E); y += 20;
    menu_font_draw_text(ot, x, (short)(y + y_offset), g_gtmenu_loc_spec_labels + 0x6C); y += 20;
    menu_font_draw_text(ot, x, (short)(y + y_offset), g_gtmenu_loc_spec_labels + 0x7D); y += 20;
    menu_font_draw_text(ot, x, (short)(y + y_offset), g_gtmenu_loc_spec_labels + 0x8E); y += 20;
    menu_font_draw_text(ot, x, (short)(y + y_offset), g_gtmenu_loc_spec_labels + 0x9C); y += 20;
    menu_font_draw_text(ot, x, (short)(y + y_offset), g_gtmenu_loc_spec_labels + 0xAA); y += 20;
    menu_font_draw_text(ot, x, (short)(y + y_offset), g_gtmenu_loc_spec_labels + 0xB7); y += 20;
    menu_font_draw_text(ot, x, (short)(y + y_offset), g_gtmenu_loc_spec_labels + 0xC5);

    crt_sprintf_gtos_alias(buf, "%d%s", convert_length_units(car->length), u_len);
    x = 270;
    y = 60 + SPEC_Y_OFFSET;
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%d%s", convert_length_units(spec->width), u_len);
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%d%s", convert_length_units(spec->height), u_len);
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%d%s", convert_length_units(spec->tread_front), u_len);
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%d%s", convert_length_units(spec->tread_rear), u_len);
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%d%s", convert_length_units(spec->wheelbase), u_len);
    menu_font_draw_text(ot, x, y, buf);

    if (car_spec_mode == 2) {
        y += 20;
        crt_sprintf_gtos_alias(buf, "%d%s", convert_weight_units(spec->mass), u_wt);
        menu_font_draw_text(ot, x, y, buf);
        y += 20;
        crt_sprintf_gtos_alias(buf, "%d%s/%drpm", convert_ps_to_hp(car_spec_power->power), u_hp, car_spec_power->power_rpm);
        menu_font_draw_text(ot, x, y, buf);
        y += 20;
        crt_sprintf_gtos_alias(buf, "%3.1t%s/%drpm", convert_torque_units(car_spec_power->torque), u_trq, car_spec_power->torque_rpm);
        menu_font_draw_text(ot, x, y, buf);
    } else {
        y += 20;
        crt_sprintf_gtos_alias(buf, "%d%s", convert_weight_units(car->mass), u_wt);
        menu_font_draw_text(ot, x, y, buf);
        y += 20;
        crt_sprintf_gtos_alias(buf, "%d%s/%drpm", convert_ps_to_hp(car->power), u_hp, car->power_rpm);
        menu_font_draw_text(ot, x, y, buf);
        y += 20;
        crt_sprintf_gtos_alias(buf, "%3.1t%s/%drpm", convert_torque_units((unsigned short)(car->torque / 10U)), u_trq, car->torque_rpm);
        menu_font_draw_text(ot, x, y, buf);
    }

    y += 20;
    crt_sprintf_gtos_alias(buf, "%s", k_gtmenu_suspension_names[car->suspension[0]]);
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%s", k_gtmenu_suspension_names[car->suspension[1]]);
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%d/%d %d", spec->tire_width[0] * 10 + 5, spec->tire_aspect[0] * 5, spec->tire_rim[0]);
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%d/%d %d", spec->tire_width[1] * 10 + 5, spec->tire_aspect[1] * 5, spec->tire_rim[1]);
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    if (rotors != 0) {
        crt_sprintf_gtos_alias(buf, "%d%s%c%d", convert_displacement_units(654), u_disp, 'x', rotors);
    } else {
        crt_sprintf_gtos_alias(buf, "%d%s", convert_displacement_units(car->displacement), u_disp);
    }
    menu_font_draw_text(ot, x, y, buf);

    crt_sprintf_gtos_alias(buf, "%s %s", k_gtmenu_valvetrain_names[car->valvetrain], k_gtmenu_engine_layout_names[car->engine_layout]);
    y += 20;
    menu_font_draw_text(ot, x, y, buf);

    crt_sprintf_gtos_alias(buf, "%s", k_gtmenu_aspiration_names[car->aspiration]);
    y += 20;
    menu_font_draw_text(ot, x, y, buf);
#else
    rect = MENU_BOX(96, 58, 495, 379);
    draw_rect_outline((void *)ot, &rect, 0x8080);

    rect = MENU_BOX(95, 57, 496, 380);
    draw_rect_outline((void *)ot, &rect, 0x8080);

    rect = MENU_BOX(265, 57, 266, 380);
    draw_rect_outline((void *)ot, &rect, 0x8080);

    y = 58;
    x = 96;
    for (i = 1; i < 16; i++) {
        rect = MENU_BOX(x, y + i * 20, x + 399, y + i * 20 + 1);
        draw_rect_outline((void *)ot, &rect, 0x8080);
    }

    menu_font_set_color(0x7f7f7f);
    menu_font_select(MENU_FONT_16);

    x = 100;
    y = 60;
    menu_font_draw_text(ot, x, y, "LENGTH"); y += 20;
    menu_font_draw_text(ot, x, y, "WIDTH"); y += 20;
    menu_font_draw_text(ot, x, y, "HEIGHT"); y += 20;
    menu_font_draw_text(ot, x, y, "TRED.F"); y += 20;
    menu_font_draw_text(ot, x, y, "TRED.R"); y += 20;
    menu_font_draw_text(ot, x, y, "WHEELBASE"); y += 20;
    menu_font_draw_text(ot, x, y, "MASS"); y += 20;
    menu_font_draw_text(ot, x, y, "OUTPUT"); y += 20;
    menu_font_draw_text(ot, x, y, "TORQUE"); y += 20;
    menu_font_draw_text(ot, x, y, "SUS.STR.F"); y += 20;
    menu_font_draw_text(ot, x, y, "SUS.STR.R"); y += 20;
    menu_font_draw_text(ot, x, y, "TIRE.F"); y += 20;
    menu_font_draw_text(ot, x, y, "TIRE.R"); y += 20;
    menu_font_draw_text(ot, x, y, "DISPLACEMENT"); y += 20;
    menu_font_draw_text(ot, x, y, "ENGINE TYPE"); y += 20;
    menu_font_draw_text(ot, x, y, "ASPIRATION");

    crt_sprintf_gtos_alias(buf, "%dmm", car->length);
    x = 270;
    y = 60;
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%dmm", spec->width);
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%dmm", spec->height);
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%dmm", spec->tread_front);
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%dmm", spec->tread_rear);
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%dmm", spec->wheelbase);
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%dkg", spec->mass);
    menu_font_draw_text(ot, x, y, buf);

    if (car_spec_mode == 2) {
        const CarSpecDyno *p = car_spec_power;
        y += 20;
        crt_sprintf_gtos_alias(buf, "%dps/%drpm", p->power, p->power_rpm);
        menu_font_draw_text(ot, x, y, buf);
        p = car_spec_power;
        y += 20;
        crt_sprintf_gtos_alias(buf, "%3.1tkgm/%drpm", p->torque, p->torque_rpm);
        menu_font_draw_text(ot, x, y, buf);
    } else {
        y += 20;
        crt_sprintf_gtos_alias(buf, "%dps/%drpm", car->power, car->power_rpm);
        menu_font_draw_text(ot, x, y, buf);
        y += 20;
        crt_sprintf_gtos_alias(buf, "%3.1tkgm/%drpm", (unsigned short)(car->torque / 10U), car->torque_rpm);
        menu_font_draw_text(ot, x, y, buf);
    }

    y += 20;
    crt_sprintf_gtos_alias(buf, "%s", car_name_string(db, car->suspension_name[0]));
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%s", car_name_string(db, car->suspension_name[1]));
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%d/%d %d", spec->tire_width[0] * 10 + 5, spec->tire_aspect[0] * 5, spec->tire_rim[0]);
    menu_font_draw_text(ot, x, y, buf);

    y += 20;
    crt_sprintf_gtos_alias(buf, "%d/%d %d", spec->tire_width[1] * 10 + 5, spec->tire_aspect[1] * 5, spec->tire_rim[1]);
    menu_font_draw_text(ot, x, y, buf);

    if (rotors != 0) {
        crt_sprintf_gtos_alias(buf, "%dcc%c%c%d", 654, 0x81, 0x7f, rotors);
    } else {
        crt_sprintf_gtos_alias(buf, "%dcc", car->displacement);
    }
    y += 20;
    menu_font_draw_text(ot, x, y, buf);

    {
        const char *valvetrain = car_name_string(db, car->valvetrain_name);
        const char *layout = car_name_string(db, car->engine_layout_name);
        crt_sprintf_gtos_alias(buf, "%s %s", valvetrain, layout);
    }
    y += 20;
    menu_font_draw_text(ot, x, y, buf);

    crt_sprintf_gtos_alias(buf, "%s", car_name_string(db, car->aspiration_name));
    y += 20;
    menu_font_draw_text(ot, x, y, buf);
#endif
}
#undef MENU_BOX

/* Car-spec page: the car's name, the page box, then the page's spec text. */
/* Car-spec page event handler: draw it, close it on triangle or square, run its links on circle or cross. */

/* Car-spec page: the car's name, the page box, then the page's spec text. */

#ifdef VERSION_EU
#define NAME_Y_OFFSET 16
#else
#define NAME_Y_OFFSET 0
#endif

struct PulseState;
int darken_box(int ot, int box, int level);
void pulse_box(int ot, int box, struct PulseState *state);

void car_spec_draw(void)
{
    int ot;
    unsigned short *car;
    struct CarDb *db;
    CarDbEntry *entry;
    char name[256];
    PackedScreenBox rect;

    ot = get_front_ot();
    car = (unsigned short *)car_spec_car;
    db = car_db_get_table(13);
    entry = db->entries;
    entry = &entry[(*car & 0xfff) - 1];
    crt_strcpy(name, car_name_string(db, entry->model_name));
    crt_strcat(name, " ");
    crt_strcat(name, car_name_string(db, entry->suffix_name));
    menu_font_draw_text(ot, 32, 32 + NAME_Y_OFFSET, name);

    {
        PackedScreenBox bounds;
        bounds.p0.s.x = 546;
        bounds.p0.s.y = 58 + NAME_Y_OFFSET;
        bounds.p1.s.x = 615;
        bounds.p1.s.y = 93 + NAME_Y_OFFSET;
        rect = bounds;
    }
    if (car_spec_mode == 2) {
        pulse_box(ot, (int)&rect, 0);
    } else {
        darken_box(ot, (int)&rect, 255);
    }
    if (car_spec_page == 0) {
        car_spec_draw_specs(car, entry);
    } else if (car_spec_page == 1) {
        car_spec_draw_fitted_parts(car);
    }
}
/* Car-spec page: its state, the rotary car table and the page's link commands. */

short car_spec_return_page = 0;
char car_spec_mode = 0;
char car_spec_page = 0;
int car_spec_car = 0;
int g_gtmenu_car_spec_record = 0;
const CarSpecDyno *car_spec_power = 0;
RotaryCar g_gtmenu_rotary_car_table[12] = {
    { (char *)g_f67c_car_0, 2 },
    { (char *)g_f67c_car_1, 3 },
    { (char *)g_f67c_car_2, 2 },
    { (char *)g_f67c_car_3, 2 },
    { (char *)g_f67c_car_4, 2 },
    { (char *)g_f67c_car_5, 2 },
    { (char *)g_f67c_car_6, 2 },
    { (char *)g_f67c_car_7, 2 },
    { (char *)g_f67c_car_8, 2 },
    { (char *)g_f67c_car_9, 4 },
    { (char *)g_f67c_car_10, 2 },
    { 0, 0 },
};
void menu_play_sfx_gtmenu(int id);
void load_menu_page(char *page_name);
int dispatch_menu_command(void);
static const char g_carspec_1[] = "CARSPEC_1";
const char g_car_spec_htm[] = "CAR-SPEC.HTM";

int car_spec_command(void)
{
    int mode = car_spec_mode;
    int handled = 0;
    const char *command = g_gtmenu_hovered_link_cmd;

    if (mode == 2) {
        if (strcmp(command, g_carspec_1) == 0) {
            menu_play_sfx_gtmenu(5);
            handled = 1;
            load_menu_page(g_car_spec_htm);
            car_spec_page = 0;
        } else if (strcmp(command, "CARSPEC_2") == 0) {
            menu_play_sfx_gtmenu(5);
            handled = 1;
            load_menu_page("CAR-SPEC2.HTM");
            car_spec_page = 1;
        }
    }
    if (!handled) {
        if (strcmp(command, "CARSPEC_BACK") == 0) {
            menu_play_sfx_gtmenu(5);
            handled = 1;
            car_spec_close();
        } else if (dispatch_menu_command() != 0) {
            handled = 1;
            car_spec_restore_default_event();
        } else {
            menu_play_sfx_gtmenu(6);
        }
    }
    return handled;
}

void car_spec_event(MenuEvent *event)
{
    switch (event->type) {
    case MENU_EVENT_DRAW:
        car_spec_draw();
        draw_menu_page(event->param);
        break;
    case MENU_EVENT_PAD_PRESS:
        if ((event->buttons & 0x9000) != 0) {
            menu_play_sfx_gtmenu(3);
            car_spec_close();
        } else if ((event->buttons & 0x6000) != 0) {
            car_spec_command();
        }
        break;
    }
}

/* Open the car-spec page for a car, keeping the page and event handler to return to. */

void car_spec_open(int car, int record, const CarSpecDyno *power, int return_page, int mode)
{
    int prev_handler;
    unsigned short page_id;

    prev_handler = g_gtmenu_active_event_handler;
    car_spec_return_page = return_page;
    car_spec_car = car;
    g_gtmenu_car_spec_record = record;
    car_spec_power = power;
    car_spec_page = 0;
    car_spec_mode = mode;
    g_gtmenu_car_spec_prev_handler = prev_handler;
    if ((signed char)mode == 2) {
        page_set_carspec2_hidden(0);
    } else {
        page_set_carspec2_hidden(1);
    }
    page_id = g_gtmenu_cur_page_id;
    g_gtmenu_active_event_handler = (int)car_spec_event;
    g_gtmenu_cur_page_id = 0x294;
    g_gtmenu_prev_page_id = page_id;
    load_menu_page((int)g_car_spec_htm);
}

#if defined(VERSION_US) || defined(VERSION_EU)

static __inline__ int use_imperial_units(unsigned int mode)
{
    return mode == 0;
}

int convert_ps_to_hp(int power)
{
    return (power * 1000) / 1014;
}

int convert_torque_units(int torque)
{
    int result = torque;

    if (use_imperial_units(*(unsigned char *)&g_gtmenu_lang_unit_mode)) {
        result = torque * 72329;
        result /= 10000;
    }
    return result;
}

int convert_weight_units(int weight)
{
    int result;

    if (use_imperial_units(*(unsigned char *)&g_gtmenu_lang_unit_mode))
        result = (weight * 22046) / 10000;
    else
        result = weight;
    return result;
}

int convert_length_units(int length)
{
    int result;

    if (use_imperial_units(*(unsigned char *)&g_gtmenu_lang_unit_mode))
        result = (length * 10) / 254;
    else
        result = length;
    return result;
}

int convert_displacement_units(int displacement)
{
    int result = displacement;

    if (use_imperial_units(*(unsigned char *)&g_gtmenu_lang_unit_mode)) {
        result = displacement * 61;
        result /= 1000;
    }
    return result;
}
#endif
