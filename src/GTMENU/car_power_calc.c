#include "car_list.h"
#include "car_setup.h"
#include "carinf_db.h"
#include "engine_curve.h"
#include "gt_crt.h"
#include "part_type.h"
#include "region.h"
#include "gtmenu_internal.h"

int garage_get_current_car(void);
void menu_font_set_color(int color);
void menu_font_draw_text(int ot, int x, int y, char *str_in);

#if defined(VERSION_US) || defined(VERSION_EU)
char dash_text[8] = "- - - -";
void menu_font_set_color(int);
int menu_font_measure_text(int unused_mode, char *text);

void draw_unfitted_power(int ot, int item, short *x, short *y)
{
    short x0 = *x;

    if ((unsigned short)(item - 0x1a) < 0x10) {
        int w;

        menu_font_set_color(0x808080);
        *y += 30;
        w = menu_font_measure_text(0, dash_text);
        *x -= w;
        menu_font_draw_text(ot, *x, *y, dash_text);
        *y += 30;
        w = menu_font_measure_text(0, dash_text);
        *x = x0 - w;
        menu_font_draw_text(ot, *x, *y, dash_text);
    }
}
#else
static const char dash_text[8] = "- - - -";
const char ps_format[8] = "%dps";

void draw_unfitted_power(int ot, int item, short *x, short *y)
{
    int text[4];
    int dst;
    int y0;
    int x0;
    int y1;
    int x1;

    if ((unsigned char)((unsigned int)(item - 0x1a & 0xffff) < 0x10) != 0) {
        menu_font_set_color(0x808080);
        *x += 0x42;
        if (garage_get_current_car() < 0) {
            crt_strcpy((int)&text, (int)dash_text);
            dst = ot;
        } else {
            crt_sprintf_gtos_alias((int)&text, (int)ps_format, *(unsigned short *)&g_gtmenu_tune_stats_before);
            dst = ot;
        }
        y0 = *(unsigned short *)y + 0x1e;
        *y = y0;
        x0 = *x;
        menu_font_draw_text(dst, x0, y0 << 0x10 >> 0x10, (int)&text);
        y1 = *(unsigned short *)y + 0x1e;
        *y = y1;
        x1 = *x;
        menu_font_draw_text(ot, x1, y1 << 0x10 >> 0x10, (int)dash_text);
    }
}
#endif

#ifndef VERSION_WEST
extern const char ps_format[];
extern char g_gtmenu_part_preview_car_visible;
extern short g_gtmenu_part_preview_car_spin;
#define SHOP_PREVIEW_VISIBLE g_gtmenu_part_preview_car_visible
#define SHOP_PREVIEW_SPIN g_gtmenu_part_preview_car_spin
#else
extern char dash_text[];
extern char g_gtmenu_tune_preview_visible;
extern short g_gtmenu_tune_preview_rot_step;
extern char g_gtmenu_loc_already_owned_label[];
extern char g_gtmenu_loc_power_unit_label[];
int convert_ps_to_hp(int power);
#define SHOP_PREVIEW_VISIBLE g_gtmenu_tune_preview_visible
#define SHOP_PREVIEW_SPIN g_gtmenu_tune_preview_rot_step
#endif
void menu_font_select(int id);
int insert_commas(char *dst, char *src);
int darken_box(int ot, int box, int level);
void pulse_box(int ot, int box, struct PulseState *state);
void car_preview_rotate_yaw(int yaw_delta);
void car_preview_set_viewport(unsigned short *viewport);
int car_preview_draw(int preview_slot);
#if !defined(VERSION_US) && !defined(VERSION_EU)
void draw_menu_icon(int ot, int x, int y, int icon);
#endif

typedef union {
    struct {
        short x;
        short y;
    } s;
    int raw;
} ShopPartScreenPoint;

typedef struct {
    ShopPartScreenPoint tl;
    ShopPartScreenPoint br;
} ShopPartScreenBox;

typedef union {
    struct {
        short x0;
        short y0;
        short x1;
        short y1;
    } s;
    int w[2];
} ShopPartRect;

void draw_shop_part_info(int ot)
{
    short sel = *(unsigned short *)&g_gtmenu_cur_page_sub_id;
#if defined(VERSION_US) || defined(VERSION_EU)
    char *unit = g_gtmenu_loc_power_unit_label;
#endif
    int val = 0;
    char buf1[128];
    char buf2[128];
    ShopPartRect r, box_rect;
    struct { short x, y; } pos;
    ShopPartRect pulse_rect, pulse_src;

#if defined(VERSION_US) || defined(VERSION_EU)
    pos.x = 0x1fe;
#else
    pos.x = 0x17e;
#endif
    pos.y = 0x130;
    if (sel >= 0x2a && sel <= 0x31) {
        pos.y = 0x14c;
    } else if (sel >= 1 && sel <= 0x15) {
        pos.y = 0x162;
    } else if (sel >= 0x16 && sel <= 0x19) {
        pos.y = 0x16d;
    }
#ifdef VERSION_EU
    pos.y += 16;
#endif

    if (g_gtmenu_cur_page_id >= 0xa5 && g_gtmenu_cur_page_id < 0x28f) {
#if !defined(VERSION_US) && !defined(VERSION_EU)
        int bx, by;
#endif
        if (g_gtmenu_tune_selected_part_ptr != 0) {
            val = part_get_price(g_gtmenu_tune_selected_part_ptr);
        }
        menu_font_set_color(0x808080);
        menu_font_select(MENU_FONT_16);

#if defined(VERSION_US) || defined(VERSION_EU)
        box_rect.s.x0 = 0x209;
        box_rect.s.y0 = 0x12b + PAL_Y_OFFSET;
        box_rect.s.x1 = 0x264;
        box_rect.s.y1 = 0x186 + PAL_Y_OFFSET;
        r = box_rect;

        if (*(unsigned char *)&g_gtmenu_part_unavailable != 0) {
            menu_font_set_color(0x807040);
            pos.x = 0x1fe - menu_font_measure_text(0, dash_text);
            menu_font_draw_text(ot, pos.x, pos.y, dash_text);
            pos.x = 0x1fe;
            draw_unfitted_power(ot, sel, &pos.x, &pos.y);
            darken_box(ot, &r, 0x60);
        } else if (*(unsigned char *)&g_gtmenu_part_already_owned != 0) {
            menu_font_set_color(0x807040);
            pos.x = 0x1fe - menu_font_measure_text(0, g_gtmenu_loc_already_owned_label);
            menu_font_draw_text(ot, pos.x, pos.y, g_gtmenu_loc_already_owned_label);
            pos.x = 0x1fe;
            draw_unfitted_power(ot, sel, &pos.x, &pos.y);
            darken_box(ot, &r, 0x60);
        } else {
            val = (unsigned int)val / 100;
            crt_sprintf_gtos_alias(buf1, "%d", val);
            insert_commas(buf2, buf1);
            pos.x = 0x1fe - menu_font_measure_text(0, buf2);
            menu_font_draw_text(ot, pos.x, pos.y, buf2);
            if (sel >= 0x1a && sel <= 0x29) {
                pos.y += 0x1e;
                crt_sprintf_gtos_alias(buf1, "%d%s", convert_ps_to_hp(*(unsigned short *)&g_gtmenu_tune_stats_before), unit);
                pos.x = 0x1fe - menu_font_measure_text(0, buf1);
                menu_font_draw_text(ot, pos.x, pos.y, buf1);
                pos.y += 0x1e;
                crt_sprintf_gtos_alias(buf1, "%d%s", convert_ps_to_hp(*(unsigned short *)&g_gtmenu_tune_stats_after), unit);
                pos.x = 0x1fe - menu_font_measure_text(0, buf1);
                menu_font_draw_text(ot, pos.x, pos.y, buf1);
            }
            if (sel == 0x19) {
                pulse_src.s.x0 = 0x62;
                pulse_src.s.y0 = 0xdb + PAL_Y_OFFSET;
                pulse_src.s.x1 = 0xb9;
                pulse_src.s.y1 = 0x10a + PAL_Y_OFFSET;
                pulse_rect = pulse_src;
                pulse_box(ot, &pulse_rect, 0);
            }
        }
#else
        bx = 0x209;
        by = 0x12b;
        box_rect.s.x0 = bx;
        box_rect.s.y0 = by;
        box_rect.s.x1 = 0x262;
        box_rect.s.y1 = 0x184;
        r = box_rect;

        if (*(unsigned char *)&g_gtmenu_part_unavailable != 0) {
            menu_font_set_color(0x807040);
            menu_font_draw_text(ot, pos.x, pos.y, "Nothing");
            draw_unfitted_power(ot, sel, &pos.x, &pos.y);
            darken_box(ot, &r, 0x60);
        } else if (*(unsigned char *)&g_gtmenu_part_already_owned != 0) {
            menu_font_set_color(0x807040);
            menu_font_draw_text(ot, pos.x, pos.y, "Already");
            draw_unfitted_power(ot, sel, &pos.x, &pos.y);
            draw_menu_icon(ot, bx, by, 0x16);
        } else {
            crt_sprintf_gtos_alias(buf1, "%d", val);
            insert_commas(buf2, buf1);
            menu_font_draw_text(ot, pos.x, pos.y, buf2);
            if (sel >= 0x1a && sel <= 0x29) {
                pos.x += 0x42;
                pos.y += 0x1e;
                crt_sprintf_gtos_alias(buf1, ps_format, *(unsigned short *)&g_gtmenu_tune_stats_before);
                menu_font_draw_text(ot, pos.x, pos.y, buf1);
                pos.y += 0x1e;
                crt_sprintf_gtos_alias(buf1, ps_format, *(unsigned short *)&g_gtmenu_tune_stats_after);
                menu_font_draw_text(ot, pos.x, pos.y, buf1);
            }
            if (sel == 0x19) {
                pulse_src.s.x0 = 0x62;
                pulse_src.s.y0 = 0xdb;
                pulse_src.s.x1 = 0xb9;
                pulse_src.s.y1 = 0x10a;
                pulse_rect = pulse_src;
                pulse_box(ot, &pulse_rect, 0);
            }
        }
#endif
        if (*(unsigned char *)&SHOP_PREVIEW_VISIBLE != 0) {
            *(ShopPartScreenBox *)&box_rect = (ShopPartScreenBox){
                (ShopPartScreenPoint){ { 0xa0, 0x37 + PAL_Y_OFFSET } },
                (ShopPartScreenPoint){ { 0x1ca, 0xf2 } }
            };
            car_preview_rotate_yaw(*(short *)&SHOP_PREVIEW_SPIN);
            car_preview_set_viewport(&box_rect);
            car_preview_draw(0);
        }
    }
}

void menu_play_sfx_gtmenu(int id);
char *part_format_name(CarListItem *part, int short_only);
void confirm_open(int kind, int subject_text, int return_page, int subject_kind);

int open_buy_part_confirm(void)
{
    unsigned char unavailable;
    int item;
    int opened;
    int text;
    int page;

    unavailable = *(unsigned char *)&g_gtmenu_part_unavailable;
    item = g_gtmenu_cur_page_sub_id;
    if (unavailable != 0 || *(unsigned char *)&g_gtmenu_part_buy_blocked != 0 || *(unsigned char *)&g_gtmenu_part_already_owned != 0 || g_gtmenu_tune_selected_part_ptr == 0) {
        menu_play_sfx_gtmenu(6);
        opened = 0;
    } else {
        menu_play_sfx_gtmenu(5);
        if ((unsigned char)((unsigned int)(item - 0x16) < 4) != 0 || (unsigned char)((unsigned int)(item - 0x21) < 3) != 0) {
            text = part_format_name((CarListItem *)g_gtmenu_tune_selected_part_ptr, 0);
            page = 1;
        } else {
            text = part_format_name((CarListItem *)g_gtmenu_tune_selected_part_ptr, 0);
            page = 0;
        }
        confirm_open(page, text, g_gtmenu_cur_page_id, 1);
        opened = 1;
    }
    return opened;
}

enum {
    SHOP_ITEM_BRAKES = 0x01,
    SHOP_ITEM_BRAKE_CONTROLLER = 0x02,
    SHOP_ITEM_SUSPENSION_SPORTS = 0x03,
    SHOP_ITEM_SUSPENSION_SEMI_RACING = 0x04,
    SHOP_ITEM_SUSPENSION_RACING = 0x05,
    SHOP_ITEM_FRONT_STABILIZER_SOFT = 0x06,
    SHOP_ITEM_FRONT_STABILIZER_MEDIUM = 0x07,
    SHOP_ITEM_FRONT_STABILIZER_HARD = 0x08,
    SHOP_ITEM_REAR_STABILIZER_SOFT = 0x09,
    SHOP_ITEM_REAR_STABILIZER_MEDIUM = 0x0a,
    SHOP_ITEM_REAR_STABILIZER_HARD = 0x0b,
    SHOP_ITEM_TRANSMISSION_CLOSE = 0x0c,
    SHOP_ITEM_TRANSMISSION_SUPER_CLOSE = 0x0d,
    SHOP_ITEM_TRANSMISSION_RACING = 0x0e,
    SHOP_ITEM_CLUTCH_SINGLE = 0x0f,
    SHOP_ITEM_CLUTCH_TWIN = 0x10,
    SHOP_ITEM_CLUTCH_TRIPLE = 0x11,
    SHOP_ITEM_FLYWHEEL_SPORTS = 0x12,
    SHOP_ITEM_FLYWHEEL_SEMI_RACING = 0x13,
    SHOP_ITEM_FLYWHEEL_RACING = 0x14,
    SHOP_ITEM_DRIVE_SHAFT = 0x15,
    SHOP_ITEM_WEIGHT_REDUCTION_1 = 0x16,
    SHOP_ITEM_WEIGHT_REDUCTION_2 = 0x17,
    SHOP_ITEM_WEIGHT_REDUCTION_3 = 0x18,
    SHOP_ITEM_RACING_MODIFICATION = 0x19,
    SHOP_ITEM_MUFFLER_SPORTS = 0x1a,
    SHOP_ITEM_MUFFLER_SEMI_RACING = 0x1b,
    SHOP_ITEM_MUFFLER_RACING = 0x1c,
    SHOP_ITEM_ROM_TUNING = 0x1d,
    SHOP_ITEM_NA_TUNING_1 = 0x1e,
    SHOP_ITEM_NA_TUNING_2 = 0x1f,
    SHOP_ITEM_NA_TUNING_3 = 0x20,
    SHOP_ITEM_PORT_POLISH = 0x21,
    SHOP_ITEM_ENGINE_BALANCE = 0x22,
    SHOP_ITEM_DISPLACEMENT_INCREASE = 0x23,
    SHOP_ITEM_INTERCOOLER_SPORTS = 0x24,
    SHOP_ITEM_INTERCOOLER_RACING = 0x25,
    SHOP_ITEM_TURBINE_1 = 0x26,
    SHOP_ITEM_TURBINE_2 = 0x27,
    SHOP_ITEM_TURBINE_3 = 0x28,
    SHOP_ITEM_TURBINE_4 = 0x29,
    SHOP_ITEM_TIRES_STAGE_3 = 0x2a,
    SHOP_ITEM_TIRES_STAGE_1 = 0x2b,
    SHOP_ITEM_TIRES_STAGE_2 = 0x2c,
    SHOP_ITEM_TIRES_STAGE_0 = 0x2d,
    SHOP_ITEM_TIRES_STAGE_7 = 0x2e,
    SHOP_ITEM_TIRES_STAGE_5 = 0x2f,
    SHOP_ITEM_TIRES_STAGE_6 = 0x30,
    SHOP_ITEM_TIRES_STAGE_4 = 0x31
};

typedef struct {
    unsigned short packed_car_id;
    unsigned short after_id_reserved;
    unsigned short part_04;
    unsigned short part_06;
    unsigned short part_08;
    unsigned short part_0a;
    unsigned short unused_part_slot;
    unsigned short part_0e;
    unsigned short part_10;
    unsigned short part_12;
    unsigned short part_14;
    unsigned short part_16;
    unsigned short part_18;
    unsigned short part_1a;
    unsigned short part_1c;
    unsigned short part_1e;
    unsigned short part_20;
    unsigned short part_22;
    unsigned short part_24;
    unsigned short part_26;
    unsigned short part_28;
    unsigned short part_2a;
    unsigned short part_2c;
    unsigned short pad_2e[25];
} CarData;

typedef struct { unsigned char pad[6]; unsigned short car_id; unsigned char stage; unsigned char after_stage_padding[3]; int price; PART_TAIL_VAR; } ClutchPartRecord;
typedef struct { unsigned char pad[16]; unsigned short car_id; unsigned char flag; unsigned char after_flag_padding; int price; PART_TAIL_VAR; } ComputerPartRecord;
typedef struct { unsigned char lead_padding; unsigned char stage; unsigned char pad[48]; unsigned short car_id; unsigned char after_car_id_padding[4]; int price; PART_TAIL_VAR; } TransmissionPartRecord;
typedef struct { unsigned char pad[16]; unsigned short car_id; unsigned char stage; unsigned char after_stage_padding; int price; PART_TAIL_VAR; } IntercoolerPartRecord;
typedef struct { unsigned char pad[16]; unsigned short car_id; unsigned char stage; unsigned char after_stage_padding[5]; int price; PART_TAIL_VAR; } Part1A;
typedef struct { unsigned char pad[54]; unsigned short car_id; unsigned char stage; unsigned char after_stage_padding[3]; int price; PART_TAIL_VAR; } SuspensionPartRecord;
typedef struct { unsigned char pad[26]; unsigned short car_id; unsigned char after_car_id_padding[15]; unsigned char stage; int price; PART_TAIL_VAR; } TurboPartRecord;

signed char g_gtmenu_part_already_owned = 0;
signed char g_gtmenu_part_unavailable = 0;
signed char g_gtmenu_part_buy_blocked = 0;
char g_gtmenu_part_preview_car_visible = 0;
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmenu_us_loc_str_buf[];
extern const char k_gtmenu_fallback_spec_str[];
char g_gtmenu_tune_preview_visible = 0;
short g_gtmenu_tune_preview_rot_step = 5;
signed char g_gtmenu_part_preview_livery_idx = 0;
#ifdef VERSION_US

#endif
char *k_gtmenu_aspiration_names[3] = {
    g_gtmenu_us_loc_str_buf + 0x5c4,
    g_gtmenu_us_loc_str_buf + 0x5cc,
    g_gtmenu_us_loc_str_buf + 0x5d2,
};
char *k_gtmenu_engine_layout_names[8] = {
    g_gtmenu_us_loc_str_buf + 0x5f5,
    g_gtmenu_us_loc_str_buf + 0x5f8,
    g_gtmenu_us_loc_str_buf + 0x5eb,
    g_gtmenu_us_loc_str_buf + 0x5ee,
    g_gtmenu_us_loc_str_buf + 0x5f1,
    g_gtmenu_us_loc_str_buf + 0x5fb,
    g_gtmenu_us_loc_str_buf + 0x604,
    g_gtmenu_us_loc_str_buf + 0x60b,
};
char *k_gtmenu_valvetrain_names[4] = {
    g_gtmenu_us_loc_str_buf + 0x612,
    g_gtmenu_us_loc_str_buf + 0x617,
    g_gtmenu_us_loc_str_buf + 0x61c,
    g_gtmenu_us_loc_str_buf + 0x620,
};
char *k_gtmenu_suspension_names[11] = {
    g_gtmenu_us_loc_str_buf + 0x508,
    g_gtmenu_us_loc_str_buf + 0x51b,
    g_gtmenu_us_loc_str_buf + 0x532,
    g_gtmenu_us_loc_str_buf + 0x548,
    g_gtmenu_us_loc_str_buf + 0x559,
    g_gtmenu_us_loc_str_buf + 0x571,
    g_gtmenu_us_loc_str_buf + 0x588,
    g_gtmenu_us_loc_str_buf + 0x59c,
    g_gtmenu_us_loc_str_buf + 0x5b2,
    (char *)k_gtmenu_fallback_spec_str,
    g_gtmenu_us_loc_str_buf + 0x631,
};
char *k_gtmenu_part_clutch_names[4] = {
    g_gtmenu_us_loc_str_buf + 0x6a4,
    g_gtmenu_us_loc_str_buf + 0x6ac,
    g_gtmenu_us_loc_str_buf + 0x6b4,
    g_gtmenu_us_loc_str_buf + 0x75d,
};
char *k_gtmenu_part_flywheel_names[3] = {
    g_gtmenu_us_loc_str_buf + 0x63e,
    g_gtmenu_us_loc_str_buf + 0x658,
    g_gtmenu_us_loc_str_buf + 0x67a,
};
char *k_gtmenu_part_gearkit_names[3] = {
    g_gtmenu_us_loc_str_buf + 0x85d,
    g_gtmenu_us_loc_str_buf + 0x869,
    g_gtmenu_us_loc_str_buf + 0x87b,
};
char *k_gtmenu_part_intercooler_names[2] = {
    g_gtmenu_us_loc_str_buf + 0x726,
    g_gtmenu_us_loc_str_buf + 0x73f,
};
char *k_gtmenu_part_weight_red_names[3] = {
    g_gtmenu_us_loc_str_buf + 0x7fd,
    g_gtmenu_us_loc_str_buf + 0x818,
    g_gtmenu_us_loc_str_buf + 0x833,
};
char *k_gtmenu_part_muffler_names[3] = {
    g_gtmenu_us_loc_str_buf + 0x6ee,
    g_gtmenu_us_loc_str_buf + 0x6f8,
    g_gtmenu_us_loc_str_buf + 0x705,
};
char *k_gtmenu_part_na_tune_names[3] = {
    g_gtmenu_us_loc_str_buf + 0x7ba,
    g_gtmenu_us_loc_str_buf + 0x7c2,
    g_gtmenu_us_loc_str_buf + 0x7cb,
};
char *k_gtmenu_part_propshaft_names[1] = {
    g_gtmenu_us_loc_str_buf + 0x6ce,
};
char *k_gtmenu_part_racemod_names[1] = {
    g_gtmenu_us_loc_str_buf + 0x88a,
};
char *k_gtmenu_part_stabilizer_names[3] = {
    g_gtmenu_us_loc_str_buf + 0x797,
    g_gtmenu_us_loc_str_buf + 0x79f,
    g_gtmenu_us_loc_str_buf + 0x7a6,
};
char *k_gtmenu_part_suspension_names[3] = {
    g_gtmenu_us_loc_str_buf + 0x6ee,
    g_gtmenu_us_loc_str_buf + 0x6f8,
    g_gtmenu_us_loc_str_buf + 0x631,
};
char *k_gtmenu_part_turbine_names[4] = {
    g_gtmenu_us_loc_str_buf + 0x7d5,
    g_gtmenu_us_loc_str_buf + 0x7df,
    g_gtmenu_us_loc_str_buf + 0x7e9,
    g_gtmenu_us_loc_str_buf + 0x7f3,
};
char *k_gtmenu_part_tire_names[8] = {
    g_gtmenu_us_loc_str_buf + 0x8b6,
    g_gtmenu_us_loc_str_buf + 0x8c8,
    g_gtmenu_us_loc_str_buf + 0x8da,
    g_gtmenu_us_loc_str_buf + 0x8ec,
    g_gtmenu_us_loc_str_buf + 0x8fe,
    g_gtmenu_us_loc_str_buf + 0x90e,
    g_gtmenu_us_loc_str_buf + 0x91e,
    g_gtmenu_us_loc_str_buf + 0x92e,
};
#else
short g_gtmenu_part_preview_car_spin = 5;
signed char g_gtmenu_part_preview_livery_idx = 0;
static signed char s_gtmenu_part_preview_livery_pad = 0;
#endif
extern CarListItem g_gtmenu_tune_part_preview;
extern char g_gtmenu_tune_spec_after[];

struct DbHdr;
void *garage_get_car(int slot_index);
unsigned short compute_car_dyno_and_gears(void *spec, void *gear_chart, unsigned short *dyno);
void build_tuned_car_spec(CarSpec *dst, TuneCar *settings, struct DbHdr *db);
void set_part_settings(TuneCar *settings, int table, void *data);

int prepare_shop_part_preview(int page_id)
{
    CarData car_before;
    CarData car_after;
    int buf1[16];
    int buf2[16];
    int db_arg;
    signed char already_fitted;
    int item_id;
    int car_key;
    signed char check_upgrade;
    CarData *cur_car;
    short car_id;
    int stage;
    int part_type;
    CarinfTable *table;
    char *entries;
    int i;
    int found;

    db_arg = car_db_get_base();
    already_fitted = 0;
    item_id = *(unsigned short *)&g_gtmenu_cur_page_sub_id;
    car_key = *(unsigned short *)&g_gtmenu_cur_maker_id;
    check_upgrade = 0;
    g_gtmenu_tune_selected_part_ptr = 0;
    *(char *)&g_gtmenu_part_buy_blocked = 0;

    if (garage_get_current_car() < 0) {
        *(char *)&g_gtmenu_part_unavailable = 1;
        return 0;
    }
    cur_car = (CarData *)garage_get_car(garage_get_current_car());
    car_db_get_table(13);
    if (car_matches_maker(cur_car, car_key) == 0) {
        *(char *)&g_gtmenu_part_unavailable = 1;
#if defined(VERSION_US) || defined(VERSION_EU)
        *(char *)&g_gtmenu_part_preview_car_visible = 1;
#endif
        return 0;
    }
    *(char *)&g_gtmenu_part_unavailable = 0;
#if defined(VERSION_US) || defined(VERSION_EU)
    *(char *)&g_gtmenu_part_preview_car_visible = 0;
#endif
    crt_memcpy(&car_before, cur_car, 0x60);
    car_before.packed_car_id++;
    crt_memcpy(&car_after, &car_before, 0x60);
    car_id = car_before.packed_car_id & 0xfff;

    stage = 0;
    switch (item_id) {
    case SHOP_ITEM_MUFFLER_SPORTS: part_type = PART_MUFFLER; stage = 0; break;
    case SHOP_ITEM_MUFFLER_SEMI_RACING: part_type = PART_MUFFLER; stage = 1; break;
    case SHOP_ITEM_MUFFLER_RACING: part_type = PART_MUFFLER; stage = 2; break;
    case SHOP_ITEM_BRAKES: part_type = PART_BRAKES; break;
    case SHOP_ITEM_BRAKE_CONTROLLER: part_type = PART_BRAKE_CONTROLLER; break;
    case SHOP_ITEM_ROM_TUNING: part_type = PART_ROM_TUNING; break;
    case SHOP_ITEM_PORT_POLISH: part_type = PART_PORT_POLISH; break;
    case SHOP_ITEM_ENGINE_BALANCE: part_type = PART_ENGINE_BALANCE; break;
    case SHOP_ITEM_NA_TUNING_1: part_type = PART_NA_TUNING; stage = 0; break;
    case SHOP_ITEM_NA_TUNING_2: part_type = PART_NA_TUNING; stage = 1; break;
    case SHOP_ITEM_NA_TUNING_3: part_type = PART_NA_TUNING; stage = 2; break;
    case SHOP_ITEM_DISPLACEMENT_INCREASE: part_type = PART_DISPLACEMENT_INCREASE; break;
    case SHOP_ITEM_TRANSMISSION_CLOSE: part_type = PART_TRANSMISSION; stage = 0; break;
    case SHOP_ITEM_TRANSMISSION_SUPER_CLOSE: part_type = PART_TRANSMISSION; stage = 1; break;
    case SHOP_ITEM_TRANSMISSION_RACING: part_type = PART_TRANSMISSION; stage = 2; break;
    case SHOP_ITEM_CLUTCH_SINGLE: part_type = PART_CLUTCH; stage = 0; break;
    case SHOP_ITEM_CLUTCH_TWIN: part_type = PART_CLUTCH; stage = 1; break;
    case SHOP_ITEM_CLUTCH_TRIPLE: part_type = PART_CLUTCH; stage = 2; break;
    case SHOP_ITEM_FLYWHEEL_SPORTS: part_type = PART_FLYWHEEL; stage = 0; break;
    case SHOP_ITEM_FLYWHEEL_SEMI_RACING: part_type = PART_FLYWHEEL; stage = 1; break;
    case SHOP_ITEM_FLYWHEEL_RACING: part_type = PART_FLYWHEEL; stage = 2; break;
    case SHOP_ITEM_DRIVE_SHAFT: part_type = PART_DRIVE_SHAFT; break;
    case SHOP_ITEM_INTERCOOLER_SPORTS: part_type = PART_INTERCOOLER; stage = 0; break;
    case SHOP_ITEM_INTERCOOLER_RACING: part_type = PART_INTERCOOLER; stage = 1; break;
    case SHOP_ITEM_TURBINE_1: part_type = PART_TURBINE; stage = 0; break;
    case SHOP_ITEM_TURBINE_2: part_type = PART_TURBINE; stage = 1; break;
    case SHOP_ITEM_TURBINE_3: part_type = PART_TURBINE; stage = 2; break;
    case SHOP_ITEM_TURBINE_4: part_type = PART_TURBINE; stage = 3; break;
    case SHOP_ITEM_SUSPENSION_SPORTS: part_type = PART_SUSPENSION; stage = 0; break;
    case SHOP_ITEM_SUSPENSION_SEMI_RACING: part_type = PART_SUSPENSION; stage = 1; break;
    case SHOP_ITEM_SUSPENSION_RACING: part_type = PART_SUSPENSION; stage = 2; break;
    case SHOP_ITEM_FRONT_STABILIZER_SOFT: part_type = PART_FRONT_STABILIZER; stage = 0; break;
    case SHOP_ITEM_FRONT_STABILIZER_MEDIUM: part_type = PART_FRONT_STABILIZER; stage = 1; break;
    case SHOP_ITEM_FRONT_STABILIZER_HARD: part_type = PART_FRONT_STABILIZER; stage = 2; break;
    case SHOP_ITEM_REAR_STABILIZER_SOFT: part_type = PART_REAR_STABILIZER; stage = 0; break;
    case SHOP_ITEM_REAR_STABILIZER_MEDIUM: part_type = PART_REAR_STABILIZER; stage = 1; break;
    case SHOP_ITEM_REAR_STABILIZER_HARD: part_type = PART_REAR_STABILIZER; stage = 2; break;
    case SHOP_ITEM_TIRES_STAGE_0: part_type = PART_TIRES; stage = 0; break;
    case SHOP_ITEM_TIRES_STAGE_1: part_type = PART_TIRES; stage = 1; break;
    case SHOP_ITEM_TIRES_STAGE_2: part_type = PART_TIRES; stage = 2; break;
    case SHOP_ITEM_TIRES_STAGE_3: part_type = PART_TIRES; stage = 3; break;
    case SHOP_ITEM_TIRES_STAGE_4: part_type = PART_TIRES; stage = 4; break;
    case SHOP_ITEM_TIRES_STAGE_5: part_type = PART_TIRES; stage = 5; break;
    case SHOP_ITEM_TIRES_STAGE_6: part_type = PART_TIRES; stage = 6; break;
    case SHOP_ITEM_TIRES_STAGE_7: part_type = PART_TIRES; stage = 7; break;
    case SHOP_ITEM_RACING_MODIFICATION: part_type = PART_RACING_MODIFICATION; break;
    case SHOP_ITEM_WEIGHT_REDUCTION_1: part_type = PART_WEIGHT_REDUCTION; stage = 0; break;
    case SHOP_ITEM_WEIGHT_REDUCTION_2: part_type = PART_WEIGHT_REDUCTION; stage = 1; break;
    case SHOP_ITEM_WEIGHT_REDUCTION_3: part_type = PART_WEIGHT_REDUCTION; stage = 2; break;
    default:
        return 0;
    }

    table = (CarinfTable *)car_db_get_table(part_type);
    entries = (char *)table + 0x18;
    crt_memset(&g_gtmenu_tune_part_preview, 0, 0x18);
    i = 0;
    found = -1;
    g_gtmenu_tune_part_preview.kind = 1;
    g_gtmenu_tune_part_preview.list_type = part_type;
    for (; found < 0 && i < table->count; i++) {
        switch (part_type) {
        case PART_MUFFLER: {
            Part1A *p = &((Part1A *)entries)[i];
            if (p->car_id == (int)car_id && p->stage == stage && p->price != 0) {
                g_gtmenu_tune_part_preview.entry.part = (unsigned char *)p;
                { short part_entry_id = i + 1; car_after.part_1a = part_entry_id; }
                found = i;
            }
            break;
        }
        case PART_BRAKES: {
            BrakePartRow *p = &((BrakePartRow *)entries)[i];
            if (p->car_id == (int)car_id && p->price != 0) {
                g_gtmenu_tune_part_preview.entry.part = (unsigned char *)p;
                { short part_entry_id = i + 1; car_after.part_06 = part_entry_id; }
                found = i;
            }
            break;
        }
        case PART_BRAKE_CONTROLLER: {
            BrakeControllerPartRow *p = &((BrakeControllerPartRow *)entries)[i];
            if (p->car_id == (int)car_id && p->flag != 0xff && p->price != 0) {
                g_gtmenu_tune_part_preview.entry.part = (unsigned char *)p;
                { short part_entry_id = i + 1; car_after.part_08 = part_entry_id; }
                found = i;
            }
            break;
        }
        case PART_ROM_TUNING: {
            ComputerPartRecord *p = &((ComputerPartRecord *)entries)[i];
            if (p->car_id == (int)car_id && p->flag != 0xff && p->price != 0) {
                g_gtmenu_tune_part_preview.entry.part = (unsigned char *)p;
                { short part_entry_id = i + 1; car_after.part_0e = part_entry_id; }
                found = i;
            }
            break;
        }
        case PART_PORT_POLISH: {
            EngineStepPartRow *p = &((EngineStepPartRow *)entries)[i];
            if (p->car_id == (int)car_id && p->price != 0) {
                g_gtmenu_tune_part_preview.entry.part = (unsigned char *)p;
                { short part_entry_id = i + 1; car_after.part_1e = part_entry_id; }
                found = i;
                if (cur_car->part_1e != 0) {
                    already_fitted = 1;
                }
            }
            check_upgrade = 1;
            break;
        }
        case PART_ENGINE_BALANCE: {
            EngineStepPartRow *p = &((EngineStepPartRow *)entries)[i];
            if (p->car_id == (int)car_id && p->price != 0) {
                g_gtmenu_tune_part_preview.entry.part = (unsigned char *)p;
                { short part_entry_id = i + 1; car_after.part_04 = part_entry_id; }
                found = i;
                if (cur_car->part_04 != 0) {
                    already_fitted = 1;
                }
            }
            check_upgrade = 1;
            break;
        }
        case PART_NA_TUNING: {
            NaTuningPartRow *p = &((NaTuningPartRow *)entries)[i];
            if (p->car_id == (int)car_id && p->stage == stage && p->price != 0) {
                g_gtmenu_tune_part_preview.entry.part = (unsigned char *)p;
                { short part_entry_id = i + 1; car_after.part_1c = part_entry_id; }
                car_after.part_2c = 0;
                found = i;
            }
            break;
        }
        case PART_DISPLACEMENT_INCREASE: {
            EngineStepPartRow *p = &((EngineStepPartRow *)entries)[i];
            if (p->car_id == (int)car_id && p->price != 0) {
                g_gtmenu_tune_part_preview.entry.part = (unsigned char *)p;
                { short part_entry_id = i + 1; car_after.part_10 = part_entry_id; }
                found = i;
                if (cur_car->part_10 != 0) {
                    already_fitted = 1;
                }
            }
            check_upgrade = 1;
            break;
        }
        case PART_TRANSMISSION: {
            TransmissionPartRecord *p = &((TransmissionPartRecord *)entries)[i];
            if (p->car_id == (int)car_id && p->stage == stage && p->price != 0) {
                g_gtmenu_tune_part_preview.entry.part = (unsigned char *)p;
                { short part_entry_id = i + 1; car_after.part_14 = part_entry_id; }
                found = i;
            }
            break;
        }
        case PART_CLUTCH: {
            ClutchPartRecord *p = &((ClutchPartRecord *)entries)[i];
            if (p->car_id == (int)car_id && p->stage == stage && p->price != 0) {
                g_gtmenu_tune_part_preview.entry.part = (unsigned char *)p;
                { short part_entry_id = i + 1; car_after.part_0a = part_entry_id; }
                found = i;
            }
            break;
        }
        case PART_FLYWHEEL: {
            CompactPartRow *p = &((CompactPartRow *)entries)[i];
            if (p->car_id == (int)car_id && p->stage == stage && p->price != 0) {
                g_gtmenu_tune_part_preview.entry.part = (unsigned char *)p;
                { short part_entry_id = i + 1; car_after.part_12 = part_entry_id; }
                found = i;
            }
            break;
        }
        case PART_DRIVE_SHAFT: {
            CompactPartRow *p = &((CompactPartRow *)entries)[i];
            if (p->car_id == (int)car_id && p->stage == stage && p->price != 0) {
                g_gtmenu_tune_part_preview.entry.part = (unsigned char *)p;
                { short part_entry_id = i + 1; car_after.part_20 = part_entry_id; }
                found = i;
            }
            break;
        }
        case PART_INTERCOOLER: {
            IntercoolerPartRecord *p = &((IntercoolerPartRecord *)entries)[i];
            if (p->car_id == (int)car_id && p->stage == stage && p->price != 0) {
                g_gtmenu_tune_part_preview.entry.part = (unsigned char *)p;
                { short part_entry_id = i + 1; car_after.part_16 = part_entry_id; }
                found = i;
            }
            break;
        }
        case PART_TURBINE: {
            TurboPartRecord *p = &((TurboPartRecord *)entries)[i];
            if (p->car_id == (int)car_id && p->stage == stage && p->price != 0) {
                g_gtmenu_tune_part_preview.entry.part = (unsigned char *)p;
                { short part_entry_id = i + 1; car_after.part_2c = part_entry_id; }
                car_after.part_1c = 0;
                found = i;
            }
            break;
        }
        case PART_SUSPENSION: {
            SuspensionPartRecord *p = &((SuspensionPartRecord *)entries)[i];
            if (p->car_id == (int)car_id && p->stage == stage && p->price != 0) {
                g_gtmenu_tune_part_preview.entry.part = (unsigned char *)p;
                { short part_entry_id = i + 1; car_after.part_28 = part_entry_id; }
                found = i;
            }
            break;
        }
        case PART_FRONT_STABILIZER: {
            CompactPartRow *p = &((CompactPartRow *)entries)[i];
            if (p->car_id == (int)car_id && p->stage == stage && p->price != 0) {
                g_gtmenu_tune_part_preview.entry.part = (unsigned char *)p;
                { short part_entry_id = i + 1; car_after.part_24 = part_entry_id; }
                found = i;
            }
            break;
        }
        case PART_REAR_STABILIZER: {
            CompactPartRow *p = &((CompactPartRow *)entries)[i];
            if (p->car_id == (int)car_id && p->stage == stage && p->price != 0) {
                g_gtmenu_tune_part_preview.entry.part = (unsigned char *)p;
                { short part_entry_id = i + 1; car_after.part_26 = part_entry_id; }
                found = i;
            }
            break;
        }
        case PART_TIRES: {
            CompactPartRow *p = &((CompactPartRow *)entries)[i];
            if (p->car_id == (int)car_id && p->stage == stage && p->price != 0) {
                g_gtmenu_tune_part_preview.entry.part = (unsigned char *)p;
                { short part_entry_id = i + 1; car_after.part_2a = part_entry_id; }
                found = i;
            }
            break;
        }
        case PART_RACING_MODIFICATION: {
            RacingModPartRow *p = &((RacingModPartRow *)entries)[i];
            if (p->car_id == (int)car_id && p->price != 0) {
                g_gtmenu_tune_part_preview.entry.part = (unsigned char *)p;
                { short part_entry_id = i + 1; car_after.part_22 = part_entry_id; }
                found = i;
                if (cur_car->part_22 != 0) {
                    already_fitted = 1;
                }
            }
            check_upgrade = 1;
            break;
        }
        case PART_WEIGHT_REDUCTION: {
            WeightReductionPartRow *p = &((WeightReductionPartRow *)entries)[i];
            if (p->car_id == (int)car_id && p->stage == stage && p->price != 0) {
                g_gtmenu_tune_part_preview.entry.part = (unsigned char *)p;
                { short part_entry_id = i + 1; car_after.part_18 = part_entry_id; }
                found = i;
                if (cur_car->part_18 != 0) {
                    if (((WeightReductionPartRow *)entries)[cur_car->part_18 - 1].stage >= stage) {
                        already_fitted = 1;
                    }
                } else if (cur_car->part_22 != 0) {
                    already_fitted = 1;
                }
            }
            check_upgrade = 1;
            break;
        }
        }
    }

    build_tuned_car_spec(&g_gtmenu_tune_spec_before, &car_before, db_arg);
    compute_car_dyno_and_gears(&g_gtmenu_tune_spec_before, buf1, &g_gtmenu_tune_stats_before);
    if (found < 0) {
        *(char *)&g_gtmenu_part_unavailable = 1;
        return 0;
    }
    g_gtmenu_tune_part_preview.index = found;
    set_part_settings(&car_after, part_type, g_gtmenu_tune_part_preview.entry.part);
    build_tuned_car_spec(&g_gtmenu_tune_spec_after, &car_after, db_arg);
    compute_car_dyno_and_gears(&g_gtmenu_tune_spec_after, buf2, &g_gtmenu_tune_stats_after);
    if (((((unsigned char *)car_part_slot_ptr(g_gtmenu_owned_parts_bitfield, part_type))[found >> 3] >> (found & 7)) & 1) != 0
        && (!check_upgrade || already_fitted)) {
        g_gtmenu_part_already_owned = 1;
    } else {
        g_gtmenu_part_already_owned = 0;
    }
    g_gtmenu_tune_selected_part_ptr = &g_gtmenu_tune_part_preview;
    return 1;
}
#if defined(VERSION_US) || defined(VERSION_EU)
static const int s_gtmenu_unknown_spec_pad = 0;
const char k_gtmenu_fallback_spec_str[] = "???";
#endif
#ifdef VERSION_EU

#endif

#ifdef VERSION_US
extern int g_gtmenu_us_power_before_part;
#define POWER_BEFORE_PART g_gtmenu_us_power_before_part
#else
extern int g_gtmenu_tune_stats_before;
#define POWER_BEFORE_PART g_gtmenu_tune_stats_before
#endif

int get_power_before_part(void)
{
    return *(unsigned short *)&POWER_BEFORE_PART;
}

int get_power_after_part(void)
{
    return *(unsigned short *)&g_gtmenu_tune_stats_after;
}

extern char g_gtmenu_tune_spec_before[];
int car_db_get_base(void);

void compute_car_spec_summary(void *garage_car)
{
    unsigned short buf[48];
    char out[64];
    int v = car_db_get_base();

    crt_memcpy(buf, garage_car, 96);
    buf[0]++;
    build_tuned_car_spec((CarSpec *)g_gtmenu_tune_spec_before, (TuneCar *)buf, (struct DbHdr *)v);
    compute_car_dyno_and_gears(g_gtmenu_tune_spec_before, out, (unsigned short *)&g_gtmenu_tune_stats_before);
}
