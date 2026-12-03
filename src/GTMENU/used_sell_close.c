#include "car_db.h"
#include "gtmenu_internal.h"
#include "gt_crt.h"
#include "page_draw.h"
#include "menu_event.h"
#include "region.h"

void menu_default_event(MenuEvent *event);

void used_sell_close(void)
{
    g_gtmenu_used_sell_has_car = 0;
    g_gtmenu_active_event_handler = (int)menu_default_event;
}

int garage_car_count(void);
void *garage_get_car(int slot_index);

int garage_find_car(void *target)
{
    int count = garage_car_count();
    int res = -1;
    int i;

    for (i = 0; i < count && res <= 0; i++) {
        if (garage_get_car(i) == target) {
            res = i;
        }
    }
    return res;
}

int garage_get_car_price(int car_index);
int garage_get_current_car(void);
int car_matches_maker(unsigned short *car, int manufacturer);
void menu_font_select(int id);
void menu_font_set_color(int color);
void menu_font_draw_text(int ot, int x, int y, char *str_in);
int insert_commas(char *dst, char *src);

void used_sell_draw_price(int ot)
{
    unsigned int bonus = 0;
    unsigned int value;
    int car;
    long long total;
    char digits[128];
    char text[128];

#ifdef VERSION_EU
    const int y = 362;
#else
    const int y = 346;
#endif
    if (garage_get_current_car() < 0) {
        menu_font_set_color(0x808080);
        menu_font_select(MENU_FONT_24);
        menu_font_draw_text(ot, 420, y, "0");
    } else {
        car = garage_get_car(garage_get_current_car());
        value = garage_get_car_price(garage_get_current_car());
        if (car_matches_maker(car, g_gtmenu_used_sell_dealer_id))
            bonus = value / 10;
        total = (long long)(value >> 1);
        total += bonus;
        menu_font_set_color(0x808080);
        menu_font_select(MENU_FONT_24);
#if defined(VERSION_US) || defined(VERSION_EU)
        total /= 100;
#endif
        crt_sprintf_gtos_alias(digits, "%Ld", total);
        insert_commas(text, digits);
        menu_font_draw_text(ot, 420, y, text);
    }
}

void menu_play_sfx_gtmenu(int id);
void confirm_open(int kind, int subject_text, int return_page, int subject_kind);
int dispatch_menu_command(void);

int used_sell_select(void)
{
    int ret = 0;

    if (strcmp(g_gtmenu_hovered_link_cmd, "USED_SELL") == 0) {
        if (garage_get_current_car() >= 0 && garage_get_car_price(garage_get_current_car()) != 0) {
            menu_play_sfx_gtmenu(5);
            confirm_open(2, g_gtmenu_used_sell_car_name, g_gtmenu_cur_page_id, 0);
            ret = 1;
        } else {
            menu_play_sfx_gtmenu(6);
        }
    } else if (dispatch_menu_command() != 0) {
        ret = 1;
        used_sell_close();
    }
    return ret;
}

typedef union {
    struct {
        short x;
        short y;
    } s;
    int raw;
} ScreenPoint;
typedef struct {
    ScreenPoint tl;
    ScreenPoint br;
} ScreenBox;
extern short g_gtmenu_used_sell_rot_step;
int car_preview_color_count_gtmenu(int car_slot);
int car_preview_get_color_gtmenu(int car_slot);
void car_preview_rotate_yaw(int yaw_delta);
void car_preview_set_viewport(unsigned short *viewport);
int car_preview_draw(int preview_slot);
void draw_logo(int ot, int spriteX, int spriteY);
char *get_back_page(void);
void load_menu_page(char *page_name);
void car_preview_set_color_gtmenu(int car_slot, int color_idx);

void used_sell_event(MenuEvent *event)
{
    int cnt = 0;

    if (g_gtmenu_used_sell_has_car != 0) {
        cnt = car_preview_color_count_gtmenu(0);
    }
    switch (event->type) {
    case MENU_EVENT_DRAW:
        draw_menu_page(event->param);
        used_sell_draw_price(event->param);
        if (g_gtmenu_used_sell_has_car == 0) {
            return;
        }
        {
            ScreenBox b = { (ScreenPoint){ { 150, 65 } }, (ScreenPoint){ { 458, 252 } } };
            car_preview_rotate_yaw(g_gtmenu_used_sell_rot_step);
            car_preview_set_viewport((unsigned short *)&b);
            car_preview_draw(0);
#ifdef VERSION_EU
            draw_logo(event->param, 192, 80);
#else
            draw_logo(event->param, 192, 64);
#endif
        }
        break;
    case MENU_EVENT_PAD_PRESS:
        if ((event->buttons & 0x9000) && get_back_page() != 0) {
            menu_play_sfx_gtmenu(3);
            used_sell_close();
            g_gtmenu_prev_page_id = g_gtmenu_cur_page_id;
            g_gtmenu_cur_page_id = *(short *)&g_gtmenu_used_sell_ret_page;
            load_menu_page(get_back_page());
        } else if (event->buttons & 0x6000) {
            used_sell_select();
        }
        break;
    }
    if (g_gtmenu_used_sell_has_car != 0) {
        if (car_preview_get_color_gtmenu(0) >= cnt) {
            car_preview_set_color_gtmenu(0, cnt - 1);
        }
    }
}

static int used_sell_has_car(void)
{
    return g_gtmenu_used_sell_has_car;
}

#ifdef VERSION_WEST
#define CAR_MAKE_NAME_OFF  0x188
#define CAR_MODEL_NAME_OFF 0x18c
#else
#define CAR_MAKE_NAME_OFF  0x18c
#define CAR_MODEL_NAME_OFF 0x194
#endif

void used_sell_open(int page)
{
    struct CarDb *car_db;
    char *car_tbl;
    unsigned short *car;
    int make_name;
    unsigned char *make;
    int model_name;

    car_db = car_db_get_table(13);
    g_gtmenu_used_sell_has_car = 0;
    g_gtmenu_used_sell_ret_page = page;
    g_gtmenu_active_event_handler = (int)used_sell_event;
    g_gtmenu_used_sell_dealer_id = g_gtmenu_cur_maker_id;
    car_tbl = (char *)car_db + 0x18;
    if (garage_get_current_car() >= 0) {
        car = garage_get_car(garage_get_current_car());
        make_name = *(int *)(car_tbl + (*car & 0xfff) * CAR_RECORD_SIZE + CAR_MAKE_NAME_OFF);
        make = string_table_nth(((struct CarNames *)(((unsigned int)make_name >> 16 << 2) + (int)car_db->names))->tab[0], make_name & 0xffff) + 1;
        model_name = *(int *)(car_tbl + (*car & 0xfff) * CAR_RECORD_SIZE + CAR_MODEL_NAME_OFF);
        crt_sprintf_gtos_alias(g_gtmenu_used_sell_car_name, "%s %s", make, string_table_nth(((struct CarNames *)(((unsigned int)model_name >> 16 << 2) + (int)car_db->names))->tab[0], model_name & 0xffff) + 1);
        g_gtmenu_used_sell_has_car = 1;
    }
}

long long __divdi3(long long, long long);
int garage_remove_car(int index);
void garage_set_current_car(int garage_index);

#ifdef VERSION_US
int credits_get(void);
void credits_set(int);
#else
#endif

int used_sell_car(void)
{
    long long total;
    int car;
    unsigned int value;
    unsigned int bonus;
    int entry;

    car_db_get_table(13);
    bonus = 0;
#ifdef VERSION_US
    total = (long long)credits_get() * 100;
#else
    total = (long long)credits_get() * 100;
#endif
    if (garage_get_current_car() < 0)
        return 0;
    car = garage_get_car(garage_get_current_car());
    value = garage_get_car_price(garage_get_current_car());
    if (value == 0)
        return 0;
    entry = garage_find_car(car);
    if (car_matches_maker(car, g_gtmenu_used_sell_dealer_id))
        bonus = value / 10;
    total += (value >> 1) + bonus;
    if (total > 200000000000LL)
        total = 200000000000LL;
#ifdef VERSION_US
    credits_set(__divdi3(total, 100LL));
#else
    credits_set(__divdi3(total, 100LL));
#endif
    garage_remove_car(entry);
    garage_set_current_car(-1);
    g_gtmenu_used_sell_has_car = 0;
    return 1;
}

void bgm_change(int);
void bgm_start(void);
void bgm_stop(void);

const char g_map_htm[] = "MAP.HTM";

void carwash_close(void)
{
    int prev_handler;
    unsigned short prev_page;

    prev_handler = g_gtmenu_carwash_prev_handler;
    *(char *)&g_gtmenu_carwash_active_flag = 0;
    g_gtmenu_active_event_handler = prev_handler;
    bgm_stop();
    bgm_change(1);
    bgm_start();
    prev_page = g_gtmenu_cur_page_id;
    g_gtmenu_cur_page_id = 1;
    g_gtmenu_prev_page_id = prev_page;
    load_menu_page((char *)g_map_htm);
}

typedef struct {
    unsigned char before_dirty_padding[90];
    unsigned short dirty;
} CarwashCarRecord;

extern const char g_map_htm[];
extern short carwash_spin;
extern short carwash_frames;

#ifdef VERSION_US
#else
#endif

int carwash_command(void)
{
    char *s = g_gtmenu_hovered_link_cmd;
#ifdef VERSION_US
    long long money = (long long)credits_get() * 100;
#else
    long long money = (long long)credits_get() * 100;
#endif
    int ret = 0;

    if (strcmp(s, "CAR_WASH") == 0) {
        if (garage_get_current_car() >= 0) {
            CarwashCarRecord *car = garage_get_car(garage_get_current_car());
            if (car->dirty != 0) {
                if (money >= 5000) {
                    int m;
                    menu_play_sfx_gtmenu(7);
                    money -= 5000;
                    carwash_spin = 400;
                    carwash_frames = 225;
                    m = (int)__divdi3(money, 100);
                    car->dirty = 0;
#ifdef VERSION_US
                    credits_set(m);
#else
                    credits_set(m);
#endif
                    ret = 1;
                } else {
                    menu_play_sfx_gtmenu(6);
                    confirm_open(15, 0, g_gtmenu_cur_page_id, 2);
                }
            } else {
                menu_play_sfx_gtmenu(6);
            }
        } else {
            menu_play_sfx_gtmenu(6);
        }
    } else if (strcmp(s, (char *)g_map_htm) == 0) {
        menu_play_sfx_gtmenu(5);
        ret = 1;
        carwash_close();
    }
    return ret;
}
