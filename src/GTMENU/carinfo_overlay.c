#include "carinfo.h"
#include "region.h"
#include "gt_crt.h"
#include "gtmenu_internal.h"

const char k_gtmenu_drivetrain_rr_str[4] = "RR";
const char k_gtmenu_drivetrain_mr_str[4] = "MR";
const char k_gtmenu_drivetrain_4wd_str[4] = "4WD";
const char k_gtmenu_drivetrain_ff_str[4] = "FF";
const char k_gtmenu_drivetrain_fr_str[4] = "FR";
extern char *drive_type_names[];
extern int carinfo_blink_timer;
extern unsigned short g_gtmenu_carinfo_racemod_flag;
extern short g_gtmenu_carinfo_car_weight;
#if defined(VERSION_US) || defined(VERSION_EU)
extern int g_gtmenu_lang_unit_mode;
extern char *k_gtmenu_unit_kg_ptr;
extern char *k_gtmenu_unit_lb_ptr;
extern char g_gtmenu_loc_price_label[];
extern char g_gtmenu_loc_drivetrain_label[];
extern char g_gtmenu_loc_power_unit_label[];
int convert_ps_to_hp(int power);
int convert_weight_units(int weight);
static __inline__ int is_imperial_units(void)
{
    return *(unsigned char *)&g_gtmenu_lang_unit_mode == 0;
}
#endif
void draw_logo(int ot, int spriteX, int spriteY);
int menu_font_measure_text(int unused_mode, char *text);
void menu_font_draw_text(int ot, int x, int y, char *str_in);
int get_front_ot(void);
int car_preview_get_color_gtmenu(int car_slot);
int car_preview_color_count_gtmenu(int car_slot);

typedef union {
    struct {
        short x0;
        short y0;
        short x1;
        short y1;
    } s;
    int w[2];
} CarInfoOverlayBox;

void carinfo_draw_overlay(void)
{
    int ot = get_front_ot();
    CarDbEntry *car = ((CarListItem *)carinfo_item)->entry.car;
#if defined(VERSION_US) || defined(VERSION_EU)
    char *hp_unit;
    char *wt_unit;
#endif
    char buf[128];
    CarInfoOverlayBox r, box_sold, box_header, box_color;
    int x;
    int y;
    int dy = 30;

#if defined(VERSION_US) || defined(VERSION_EU)
    if (is_imperial_units()) {
        hp_unit = g_gtmenu_loc_power_unit_label;
        wt_unit = k_gtmenu_unit_lb_ptr;
    } else {
        hp_unit = g_gtmenu_loc_power_unit_label;
        wt_unit = k_gtmenu_unit_kg_ptr;
    }
#endif

    menu_font_set_color(0x808080);
    menu_font_select(MENU_FONT_16);

    x = 128;
    y = 98 + PAL_Y_OFFSET;
    if (g_gtmenu_carinfo_racemod_flag == 0) {
        const char *name = g_gtmenu_carinfo_color_names + (car_preview_get_color_gtmenu(0) << 6);
        if (name != 0) {
            menu_font_draw_text(ot, x, y, name);
        } else {
            menu_font_draw_text(ot, x, y, "Unknown");
        }
    }

    y = 0x114 + PAL_Y_OFFSET;
    if (((CarListItem *)carinfo_item)->not_for_sale != 0) {
        box_sold.s.x0 = 0x209;
        box_sold.s.y0 = 0x12a + PAL_Y_OFFSET;
        box_sold.s.x1 = 0x264;
        box_sold.s.y1 = 0x185 + PAL_Y_OFFSET;
        r = box_sold;
        darken_box(ot, &r, 0x60);
    } else if (carinfo_mode != 2) {
        int col = 0x80;
        if (carinfo_blink_timer >= 0x1b) {
            col = 0x8080;
        }
        menu_font_set_color(col);
        menu_font_select(MENU_FONT_16);
#if defined(VERSION_US) || defined(VERSION_EU)
        menu_font_draw_text(ot, 0x6c, y, g_gtmenu_loc_price_label);
        x = menu_font_measure_text(0, g_gtmenu_loc_price_label) + 0x7c;
#else
        menu_font_draw_text(ot, 0x6c, y, "PRICE: ");
        x = menu_font_measure_text(0, "PRICE: ") + 0x6c;
#endif
        if (((CarListItem *)carinfo_item)->price == 0) {
            font_print_amount((void *)ot, x, y, 0, (long long)(unsigned int)car->price);
        } else {
            font_print_amount((void *)ot, x, y, 0, (long long)((CarListItem *)carinfo_item)->price);
        }
    }

    menu_font_set_color(0x808080);
    menu_font_select(MENU_FONT_24);
    x = 0x6c;
    y += dy;
#if defined(VERSION_US) || defined(VERSION_EU)
    crt_sprintf_gtos_alias(buf, "%s %s", g_gtmenu_loc_drivetrain_label, drive_type_names[car->drivetrain]);
#else
    crt_sprintf_gtos_alias(buf, "TYPE %s", drive_type_names[car->drivetrain]);
#endif
    menu_font_draw_text(ot, x, y, buf);

    y += dy;
#if defined(VERSION_US) || defined(VERSION_EU)
    if (*(unsigned char *)&carinfo_mode < 2) {
        crt_sprintf_gtos_alias(buf, "%d%s", convert_ps_to_hp(car->power), hp_unit);
    } else {
        crt_sprintf_gtos_alias(buf, "%d%s", convert_ps_to_hp(*(unsigned short *)g_gtmenu_carinfo_perf_stats), hp_unit);
    }
#else
    if (*(unsigned char *)&carinfo_mode < 2) {
        crt_sprintf_gtos_alias(buf, "%dps", car->power);
    } else {
        crt_sprintf_gtos_alias(buf, "%dps", *(unsigned short *)g_gtmenu_carinfo_perf_stats);
    }
#endif
    menu_font_draw_text(ot, x, y, buf);

    y += dy;
#if defined(VERSION_US) || defined(VERSION_EU)
    if (*(unsigned char *)&carinfo_mode < 2) {
        crt_sprintf_gtos_alias(buf, "%d%s\n", convert_weight_units(car->mass), wt_unit);
    } else {
        crt_sprintf_gtos_alias(buf, "%d%s\n", convert_weight_units(g_gtmenu_carinfo_car_weight), wt_unit);
    }
#else
    if (*(unsigned char *)&carinfo_mode < 2) {
        crt_sprintf_gtos_alias(buf, "%dkg\n", car->mass);
    } else {
        crt_sprintf_gtos_alias(buf, "%dkg\n", g_gtmenu_carinfo_car_weight);
    }
#endif
    menu_font_draw_text(ot, x, y, buf);

    if (*(unsigned char *)&carinfo_mode == 1 || *(unsigned char *)&carinfo_mode == 2) {
        box_header.s.x0 = 0x1e0;
        box_header.s.y0 = 0x3c + PAL_Y_OFFSET;
        box_header.s.x1 = 0x265;
        box_header.s.y1 = 0x5b + PAL_Y_OFFSET;
        box_sold = box_header;
        darken_box(ot, &box_sold, 0xff);
    }

    if (carinfo_mode == 0) {
        box_color.s.x0 = 0x62;
        box_color.s.y0 = 0xdb + PAL_Y_OFFSET;
        box_color.s.x1 = 0xb9;
        box_color.s.y1 = 0x10a + PAL_Y_OFFSET;
        box_header = box_color;
        if (car_preview_color_count_gtmenu(0) >= 2) {
            pulse_box(ot, &box_header, 0);
        } else {
            darken_box(ot, &box_header, 0x60);
        }
    }

    draw_logo(ot, 0x160, 0xf0 + PAL_Y_OFFSET);
    carinfo_blink_timer++;
    if (carinfo_blink_timer >= 0x38) {
        carinfo_blink_timer = 0;
    }
}
