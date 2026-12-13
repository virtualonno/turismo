#include "carinfo.h"
#include "region.h"
#include "gt_crt.h"
#include "gtmenu_internal.h"
#include "menu_event.h"
#include "menu_overlays.h"
#include "page_draw.h"
#include "rotary_car.h"
#include "screen_rect.h"
#include "car_setup.h"
#include "carinf_db.h"
#include "engine_curve.h"
#include "garage_car.h"
#include "page_widget.h"

static CarListItem g_gtmenu_carinfo_dealer_offer;
static CarListItem g_gtmenu_carinfo_garage_item;
static char g_gtmenu_carinfo_confirm_text[128];
static char g_gtmenu_carinfo_color_names[16 * 64];
static GarageCar carinfo_car;
static struct CarPreviewViewportRect g_gtmenu_carinfo_model_rect;

const char k_gtmenu_drivetrain_rr_str[4] = "RR";
const char k_gtmenu_drivetrain_mr_str[4] = "MR";
const char k_gtmenu_drivetrain_4wd_str[4] = "4WD";
const char k_gtmenu_drivetrain_ff_str[4] = "FF";
const char k_gtmenu_drivetrain_fr_str[4] = "FR";
extern char *drive_type_names[];
extern int carinfo_blink_timer;
extern short g_gtmenu_carinfo_car_weight;
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmenu_loc_price_label[];
extern char g_gtmenu_loc_drivetrain_label[];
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
    if (carinfo_car.racing_modification == 0) {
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

/* Car-info screen: leave for the page it was opened from. */

void menu_default_event(MenuEvent *event);
char *page_id_to_name(int id);
void load_menu_page(char *page_name);

void carinfo_close(void)
{
    short page = carinfo_return_page;
    short prev;

    g_gtmenu_active_event_handler = (int)menu_default_event;
    prev = g_gtmenu_cur_page_id;
    carinfo_active = 0;
    g_gtmenu_prev_page_id = prev;
    g_gtmenu_cur_page_id = page;
    g_gtmenu_prev_page_id = CARINFO_PAGE;
    load_menu_page(page_id_to_name(page));
}

/* Car-info screen: hand events back to the page handler without opening a page. */

void carinfo_leave(void)
{
    carinfo_active = 0;
    g_gtmenu_active_event_handler = (int)menu_default_event;
}

/* Car-info screen: carry out a CARINFO_* page command. */

void menu_play_sfx_gtmenu(int id);
void carinfo_close(void);
void carinfo_leave(void);
void carinfo_select_garage_car(void);
void car_preview_next_color_gtmenu(int car_slot);
void confirm_open(int kind, int subject_text, int return_page, int subject_kind);
int dispatch_menu_command(void);

int carinfo_command(void)
{
    const char *command = (const char *)g_gtmenu_hovered_link_cmd;
    int color = car_preview_get_color_gtmenu(0);
    int handled = 0;

    if (command == 0)
        return 0;
    if (strcmp(command, "CARINFO_COLOR_NEXT") == 0) {
        if (car_preview_color_count_gtmenu(0) >= 2) {
            menu_play_sfx_gtmenu(5);
            car_preview_next_color_gtmenu(0);
            handled = 1;
            (carinfo_car.code) = ((carinfo_car.code) & 0xfff) | (color << 12);
        } else {
            menu_play_sfx_gtmenu(6);
        }
    } else if (strcmp(command, "CARINFO_NEXT") == 0 ||
               strcmp(command, "CARINFO_PREV") == 0) {
        return handled;
    } else if (strcmp(command, "CARINFO_BACK") == 0) {
        menu_play_sfx_gtmenu(5);
        carinfo_close();
        handled = 1;
    } else if (strcmp(command, "CARINFO_MORE") == 0) {
        menu_play_sfx_gtmenu(5);
#if defined(VERSION_US) || defined(VERSION_EU)
        carinfo_more_open(&carinfo_car.code, carinfo_return_page, 0);
#else
        carinfo_more_open_jp(&carinfo_car, carinfo_return_page, 0);
#endif
        handled = 1;
    } else if (strcmp(command, "CARINFO_SPEC") == 0) {
        menu_play_sfx_gtmenu(5);
        if ((unsigned char)carinfo_mode < 2)
            car_spec_open((int)&carinfo_car, g_gtmenu_carinfo_car_spec, (const CarSpecDyno *)g_gtmenu_carinfo_perf_stats, carinfo_return_page, 0);
        else
            car_spec_open((int)&carinfo_car, g_gtmenu_carinfo_car_spec, (const CarSpecDyno *)g_gtmenu_carinfo_perf_stats, carinfo_return_page, 2);
        handled = 1;
    } else if (strcmp(command, "CARINFO_BUY") == 0) {
        if (((CarListItem *)carinfo_item)->not_for_sale != 0) {
            menu_play_sfx_gtmenu(6);
        } else {
            menu_play_sfx_gtmenu(5);
            confirm_open(0, g_gtmenu_carinfo_confirm_text, carinfo_return_page, 0);
        }
        handled = 1;
    } else if (strcmp(command, "CARINFO_CHANGE") == 0) {
        menu_play_sfx_gtmenu(5);
        handled = 1;
        carinfo_select_garage_car();
        confirm_open(3, g_gtmenu_carinfo_confirm_text, carinfo_return_page, 0);
    } else {
        carinfo_leave();
        handled = dispatch_menu_command() != 0;
    }
    return handled;
}

/* kept: the definition takes unsigned short; that prototype compiles differently here */
void car_preview_rotate_yaw(int yaw_delta);
void carinfo_draw(int ot);
void draw_game_day(int ot);

void carinfo_event(MenuEvent *event)
{
    switch (event->type) {
    case MENU_EVENT_DRAW:
        car_preview_rotate_yaw(*(short *)&carinfo_car_spin);
        carinfo_draw(event->param);
        draw_current_car_name(event->param);
        draw_credit_balance(event->param);
        draw_game_day(event->param);
        draw_menu_page(event->param);
        break;
    case MENU_EVENT_PAD_PRESS:
        if ((event->buttons & 0x9000) != 0) {
            menu_play_sfx_gtmenu(3);
            carinfo_close();
        } else if ((event->buttons & 0x6000) != 0) {
            carinfo_command();
        }
        break;
    }
}

/* Car-info screen: set the box the car model is drawn in. */

typedef struct {
    int xy;
    int wh;
} CarPreviewRectWords;
void set_car_model_rect(int *box)
{
    CarPreviewRectWords *dst = (CarPreviewRectWords *)&g_gtmenu_carinfo_model_rect;
    int xy_word;
    int wh_word;

    xy_word = box[0];
    wh_word = box[1];
    dst->xy = xy_word;
    dst->wh = wh_word;
}

/* Car-info screen: whether it is showing. */

int carinfo_is_active(void)
{
    return carinfo_active;
}

/* Car-info screen: draw it each frame; the car model fills the view box. */

#if defined(VERSION_US) || defined(VERSION_EU)
int darken_box(int ot, int box, int level);
#endif
void carinfo_draw_overlay(void);
void car_preview_set_viewport(unsigned short *viewport);
int car_preview_draw(int preview_slot);

void carinfo_draw(int ot)
{
    PackedScreenBox view = { (PackedScreenPoint){{150, 55}}, (PackedScreenPoint){{458, 242}} };
#if defined(VERSION_US) || defined(VERSION_EU)
    PackedScreenBox more_box, values;

    values.p0.s.x = 448;
#ifdef VERSION_EU
    values.p0.s.y = 338;
    values.p1.s.x = 517;
    values.p1.s.y = 407;
#else
    values.p0.s.y = 322;
    values.p1.s.x = 517;
    values.p1.s.y = 391;
#endif
    more_box = values;
#endif
    carinfo_draw_overlay();
    car_preview_set_viewport((unsigned short *)&view);
    car_preview_draw(0);
#if defined(VERSION_US) || defined(VERSION_EU)
    if (carinfo_no_more != 0) {
        darken_box(ot, (int)&more_box, 96);
    }
#endif
}

#if defined(VERSION_US) || defined(VERSION_EU)
/* Car-info screen: whether MORE has nothing to show (no more-info page, not on a maker's special page). */
#ifdef VERSION_US
extern unsigned short g_gtmenu_eu_active_event_handler;
#else
extern unsigned short g_gtmenu_eu_cur_page_id;
#endif
int car_has_more_info(const char *code);

int carinfo_more_unavailable(const char *name)
{
#ifdef VERSION_US
    unsigned short page = g_gtmenu_eu_active_event_handler;
#else
    unsigned short page = g_gtmenu_eu_cur_page_id;
#endif
    int result = 0;

    if (!car_has_more_info(name)) {
        if (page != 50 && page != 54 && page != 62 && page != 70 && page != 58)
            result = page != 66;
    }
    return result;
}
#endif

/* Car-info screen: open it for a list page's car offer; also the screen's state. */

#if defined(VERSION_US) || defined(VERSION_EU)
char carinfo_no_more = 0;
#endif
char carinfo_active = 0;
char carinfo_mode = 0;
short carinfo_return_page = 0;
int carinfo_item = 0;
int carinfo_car_spin = 5;   /* model turn per frame */
char *drive_type_names[5] = {
    (char *)k_gtmenu_drivetrain_fr_str, (char *)k_gtmenu_drivetrain_ff_str, (char *)k_gtmenu_drivetrain_4wd_str, (char *)k_gtmenu_drivetrain_mr_str,
    (char *)k_gtmenu_drivetrain_rr_str,
};
int carinfo_blink_timer = 0;   /* frames, 0..55 */
int car_db_get_base(void);
void page_open_carinfo(int page_id);
void carinfo_event(MenuEvent *event);
#if defined(VERSION_US) || defined(VERSION_EU)
int carinfo_more_unavailable(const char *name);
#endif
void car_preview_set_color_gtmenu(int car_slot, int color_idx);
struct MenuCarRequest;
int car_preview_open_gtmenu(struct MenuCarRequest *request, struct CarPreviewViewportRect r, int racing_mod, int load_flags);
void car_preview_set_dirt(int dirt_level);
unsigned short compute_car_dyno_and_gears(void *spec, void *gear_chart, unsigned short *dyno);
int find_carcode_index(int code);
struct DbHdr;
void build_tuned_car_spec(CarSpec *dst, TuneCar *settings, struct DbHdr *db);
int get_car_color_count_gtmenu(int car_index);
int get_car_color_table(int car_idx);
int get_car_color_name(int car, int code, CarinfDb *db);

int carinfo_open_list(CarListItem *item, int return_page)
{
    int db_base;
    int v2;
    int v3;
    int v4;
    int v5;
    int v6;
    int v9;
    int v8;
    int v10;
    int gear_chart[18];
    unsigned short v11;

    db_base = car_db_get_base();
    v2 = (int)item->entry.car;
    carinfo_return_page = return_page;
    carinfo_item = (int)item;
    crt_memset((int)g_gtmenu_carinfo_confirm_text, 0, 0x80);
    carinfo_active = 1;
    carinfo_mode = 1;
    crt_memset(&carinfo_car, 0, sizeof(carinfo_car));
#if defined(VERSION_US) || defined(VERSION_EU)
    {
        int unavailable = carinfo_more_unavailable(v2);
        int car = (int)item->entry.car;
        carinfo_no_more = unavailable;
        v3 = find_carcode_index(car);
    }
#else
    v3 = find_carcode_index((int)item->entry.car);
#endif
    v4 = get_car_color_count_gtmenu(v3);
    v5 = get_car_color_table(v3);
    v6 = find_car_color_by_key(item->color, v5);
    if (v6 >= v4 || v6 < 0) {
        v6 = 0;
    }
    car_preview_set_color_gtmenu(0, v6);
    carinfo_car.code = (short)(item->index + 1 | v6 << 0xc);
    v8 = 0;
    if (v4 > 0) {
        v9 = (int)g_gtmenu_carinfo_color_names;
        do {
            v10 = get_car_color_name(carinfo_car.code & 0xfff, find_car_color_code(v8, v5) << 0x18 >> 0x18, db_base);
            crt_strcpy((v8 << 6) + v9, v10);
            ++v8;
        } while (v8 < v4);
    }
    build_tuned_car_spec((int)g_gtmenu_carinfo_car_spec, (int)&carinfo_car, db_base);
    compute_car_dyno_and_gears((int)g_gtmenu_carinfo_car_spec, (int)&gear_chart, (int)g_gtmenu_carinfo_perf_stats);
    v11 = *(unsigned short *)&g_gtmenu_cur_page_id;
    g_gtmenu_active_event_handler = (int)carinfo_event;
    *(short *)&g_gtmenu_cur_page_id = CARINFO_PAGE;
    *(short *)&g_gtmenu_prev_page_id = v11;
    page_open_carinfo(return_page);
    car_preview_open_gtmenu((struct MenuCarRequest *)carinfo_item, g_gtmenu_carinfo_model_rect, 0, 0);
    car_preview_set_dirt(0);
    return car_logo_load(v2);
}

/* Car-info screen: open it for a car by its database index (colour in the top 4 bits). */

void carinfo_open_car(unsigned short car_id, int return_page)
{
    int v4;
    int v2;
    int v7;
    int v8;
    int v9;
    int v10;
    int v13;
    int gear_chart[18];
    unsigned short v14;

    v4 = (int)car_db_get_table(13)->entries;
    v2 = car_db_get_base();
#if defined(VERSION_US) || defined(VERSION_EU)
    v4 += (car_id & 0xfff) * 424;
#else
    v4 += (car_id & 0xfff) * 448;
#endif
    g_gtmenu_carinfo_dealer_offer.kind = 0;
    g_gtmenu_carinfo_dealer_offer.entry.car = (CarDbEntry *)v4;
    if (g_gtmenu_carinfo_dealer_offer.entry.car->price == 0) {
        g_gtmenu_carinfo_dealer_offer.not_for_sale = 1;
    } else {
        g_gtmenu_carinfo_dealer_offer.not_for_sale = 0;
    }
    g_gtmenu_carinfo_dealer_offer.index = car_id;
    carinfo_item = (int)&g_gtmenu_carinfo_dealer_offer;
    carinfo_return_page = return_page;
    crt_memset((int)g_gtmenu_carinfo_confirm_text, 0, 0x80);
    carinfo_active = 1;
    carinfo_mode = 0;
    crt_memset(&carinfo_car, 0, sizeof(carinfo_car));
    carinfo_car.code = (short)((car_id & 0xfff) + 1);
#if defined(VERSION_US) || defined(VERSION_EU)
    carinfo_no_more = carinfo_more_unavailable(v4);
#endif
    v7 = find_carcode_index(v4);
    v8 = get_car_color_count_gtmenu(v7);
    v9 = get_car_color_table(v7);
    v10 = 0;
    if (v8 > 0) {
        do {
            v13 = get_car_color_name((car_id & 0xfff) + 1, find_car_color_code(v10, v9) << 0x18 >> 0x18, v2);
            crt_strcpy((v10 << 6) + (int)g_gtmenu_carinfo_color_names, v13);
            ++v10;
        } while (v10 < v8);
    }
    car_preview_set_color_gtmenu(0, car_id >> 0xc);
    build_tuned_car_spec((int)g_gtmenu_carinfo_car_spec, (int)&carinfo_car, v2);
    compute_car_dyno_and_gears((int)g_gtmenu_carinfo_car_spec, (int)&gear_chart, (int)g_gtmenu_carinfo_perf_stats);
    v14 = *(unsigned short *)&g_gtmenu_cur_page_id;
    g_gtmenu_active_event_handler = (int)carinfo_event;
    *(short *)&g_gtmenu_cur_page_id = CARINFO_PAGE;
    *(short *)&g_gtmenu_prev_page_id = v14;
    page_open_carinfo(return_page);
    car_preview_open_gtmenu((struct MenuCarRequest *)carinfo_item, g_gtmenu_carinfo_model_rect, 0, 0);
    car_preview_set_dirt(0);
    car_logo_load(v4);
}

/* Car-info screen: open it for a car of the player's garage. */

void *garage_get_car(int slot_index);
void load_menu_page(char *page_name);

int carinfo_open_garage(int slot, int return_page)
{
    GarageCar *car;
    int entry;
    int base;
    int color;
    unsigned short code;
    int index;
    unsigned short code_again;
    int carcode;
    int color_count;
    int colors;
    int names;
    int name;
    int gear_chart[18];
    unsigned short prev_page;

    car = garage_get_car(slot);
    entry = (int)car_db_get_table(13)->entries;
    base = car_db_get_base();
    code = car->code;
    g_gtmenu_carinfo_garage_item.kind = 0;
    carinfo_item = (int)&g_gtmenu_carinfo_garage_item;
#if defined(VERSION_US) || defined(VERSION_EU)
    carinfo_active = 1;
    carinfo_return_page = return_page;
    g_gtmenu_carinfo_garage_item.index = slot;
    carinfo_mode = 2;
    index = code & 0xfff;
    entry += index * 424;
    g_gtmenu_carinfo_garage_item.entry.car = (CarDbEntry *)entry;
    {
        int no_more = carinfo_more_unavailable(entry);
        code_again = car->code;
        carinfo_no_more = no_more;
    }
#else
    carinfo_return_page = return_page;
    g_gtmenu_carinfo_garage_item.index = slot;
    carinfo_active = 1;
    index = code & 0xfff;
    entry += index * 448;
    g_gtmenu_carinfo_garage_item.entry.car = (CarDbEntry *)entry;
    code_again = car->code;
    carinfo_mode = 2;
#endif
    car_preview_set_color_gtmenu(0, (unsigned int)code_again >> 0xc);
    carcode = find_carcode_index(entry);
    color_count = get_car_color_count_gtmenu(carcode);
    colors = get_car_color_table(carcode);
    color = 0;
    if (color_count > 0) {
        names = (int)g_gtmenu_carinfo_color_names;
        do {
            name = get_car_color_name((car->code & 0xfff) + 1, (char)find_car_color_code(color, colors), base);
            crt_strcpy((color << 6) + names, name);
            ++color;
        } while (color < color_count);
    }
    crt_memcpy(&carinfo_car, car, sizeof(carinfo_car));
    carinfo_car.code += 1;
    build_tuned_car_spec((int)g_gtmenu_carinfo_car_spec, (int)&carinfo_car, base);
    compute_car_dyno_and_gears((int)g_gtmenu_carinfo_car_spec, (int)&gear_chart, (int)g_gtmenu_carinfo_perf_stats);
    prev_page = g_gtmenu_cur_page_id;
    g_gtmenu_active_event_handler = (int)carinfo_event;
    g_gtmenu_cur_page_id = CARINFO_PAGE;
    g_gtmenu_prev_page_id = prev_page;
    load_menu_page("GARAGE-CAR.HTM");
    car_preview_open_gtmenu((struct MenuCarRequest *)carinfo_item, g_gtmenu_carinfo_model_rect, car->racing_modification != 0, 0);
    car_preview_set_dirt(car->dirt);
    return car_logo_load(entry);
}

typedef struct {
    unsigned char lead_padding[388];
    unsigned int price;
} CarInfoBuySpec;

typedef struct {
    unsigned char lead_padding[12];
    CarInfoBuySpec *spec;
    int price;
} CarInfoBuyOffer;

int car_preview_get_color_gtmenu(int car_slot);
int garage_add_car(int entry, int flags);
long long __divdi3(long long, long long);
int garage_get_current_car(void);
int garage_car_count(void);
void garage_set_current_car(int garage_index);

int credits_get(void);
void credits_set(int credits);
int carinfo_buy_car(void)
{
    CarInfoBuyOffer *car = carinfo_item;
    long long money = (long long)credits_get() * 100;
    long long price;
    int ret = 0;

    price = (car->price != 0) ? (long long)car->price : (long long)car->spec->price;
    if (money < price) {
        return 2;
    }
    if (garage_add_car((int)car, (signed char)car_preview_get_color_gtmenu(0)) != 0) {
        ret = 3;
    } else {
        if (car->price != 0) {
            money -= (long long)car->price;
        } else {
            money -= (long long)car->spec->price;
        }
        credits_set((int)__divdi3(money, 100));
        if (garage_get_current_car() < 0) {
            ret = 1;
            garage_set_current_car(garage_car_count() - 1);
        }
    }
    return ret;
}

/* Makes the car-info screen's garage car the current car and syncs its special parts. */

int parts_sync_special_car(int car_entry);

void carinfo_select_garage_car(void)
{
    int slot;
    int car;

    garage_set_current_car(((CarListItem *)carinfo_item)->index);
    slot = garage_get_current_car();
    car = garage_get_car(slot);
    parts_sync_special_car(car);
}

int carinfo_get_spec_buf(void)
{
    return (int)g_gtmenu_carinfo_car_spec;
}

void shop_build_car_list(char maker, char list_type);

void dealer_list_prepare(int maker, int list_type)
{
    shop_build_car_list(maker, list_type);
}

/* A dealer page's scroll list widget: the list of the primary items, its first slot selected,
   and the last selection restored when returning from page 661. */

int item_list_primary(void);
struct ScrollListObject *scroll_list_create_gtmenu(struct ScrollListRect *r, int list_ptr, char price_mode);
void scroll_list_set_slot_gtmenu(int widget_ptr, int slot_index);
void scroll_list_activate_gtmenu(int input_mode);
void scroll_list_restore_selected(void);

CreatedList dealer_list_create(PageWidget *widget)
{
    /* preserves original stack frame layout and zero-init stores */
    struct { int a, b; } zeroed;
    CreatedList result;
    ScrollList *list;

    zeroed.b = 0;
    zeroed.a = 0;
    list = (ScrollList *)scroll_list_create_gtmenu((struct ScrollListRect *)widget, item_list_primary(), 1);
    if (list == 0) {
        result.list = 0;
        return result;
    }
    scroll_list_set_slot_gtmenu(list, 0);
    if (list->items->head != 0) {
        scroll_list_activate_gtmenu(2);
        if (g_gtmenu_prev_page_id == 661) {
            scroll_list_restore_selected();
        }
    }
    result.list = list;
    return result;
}
