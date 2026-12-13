#include "menu_sfx.h"
#include "gtmenu_internal.h"
#include "car_db.h"
#include "gt_crt.h"
#include "page_draw.h"
#include "menu_event.h"
#include "region.h"
#include "garage_car.h"
#include "screen_rect.h"

extern char g_gtmenu_gamemode_page_name[];
void load_menu_page(char *page_name);

int title_timeout(void)
{
    int ret;
    short *cnt;
    short v;
    unsigned short prev;

    ret = 0;
    if (g_gtmenu_cur_page_id == 655) {
        cnt = &g_gtmenu_title_idle_frames;
        v = *cnt + 1;
        *cnt = v;
        if (v >= 900) {
            prev = g_gtmenu_cur_page_id;
            g_gtmenu_cur_page_id = 656;
            g_gtmenu_prev_page_id = prev;
            ret = 1;
            load_menu_page(g_gtmenu_gamemode_page_name);
        }
    }
    return ret;
}

void menu_default_event(MenuEvent *event);

void used_sell_close(void)
{
    g_gtmenu_used_sell_has_car = 0;
    g_gtmenu_active_event_handler = (int)menu_default_event;
}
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
void menu_font_draw_text(int ot, int x, int y, char *str_in);

static void used_sell_draw_price(int ot)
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
void confirm_open(int kind, int subject_text, int return_page, int subject_kind);

static int used_sell_select(void)
{
    int ret = 0;

    if (strcmp(g_gtmenu_hovered_link_cmd, "USED_SELL") == 0) {
        if (garage_get_current_car() >= 0 && garage_get_car_price(garage_get_current_car()) != 0) {
            menu_play_sfx_gtmenu(MENU_SFX_CONFIRM);
            confirm_open(2, g_gtmenu_used_sell_car_name, g_gtmenu_cur_page_id, 0);
            ret = 1;
        } else {
            menu_play_sfx_gtmenu(MENU_SFX_ERROR);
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
void car_preview_set_viewport(unsigned short *viewport);
void draw_logo(int ot, int spriteX, int spriteY);

static void used_sell_event(MenuEvent *event)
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
            menu_play_sfx_gtmenu(MENU_SFX_CANCEL);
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
extern short carwash_spin;
extern short carwash_frames;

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
                    menu_play_sfx_gtmenu(SHOP_SFX_CAR_WASH);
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
                    menu_play_sfx_gtmenu(MENU_SFX_ERROR);
                    confirm_open(15, 0, g_gtmenu_cur_page_id, 2);
                }
            } else {
                menu_play_sfx_gtmenu(MENU_SFX_ERROR);
            }
        } else {
            menu_play_sfx_gtmenu(MENU_SFX_ERROR);
        }
    } else if (strcmp(s, (char *)g_map_htm) == 0) {
        menu_play_sfx_gtmenu(MENU_SFX_CONFIRM);
        ret = 1;
        carwash_close();
    }
    return ret;
}

void carwash_draw(int ot)
{
    PackedScreenBox first = { (PackedScreenPoint) {{50, 70}}, (PackedScreenPoint) {{421, 366}} };
    PackedScreenBox second, secondValues;
    int cur_ot, cur_car;
    int flag;

    secondValues.p0.s.x = 486;
#ifdef VERSION_EU
    secondValues.p0.s.y = 242;
#else
    secondValues.p0.s.y = 226;
#endif
    secondValues.p1.s.x = 616;
#ifdef VERSION_EU
    secondValues.p1.s.y = 372;
#else
    secondValues.p1.s.y = 356;
#endif
    flag = *(char *)&g_gtmenu_carwash_active_flag;
    second = secondValues;
    if (flag != 0) {
        car_preview_set_viewport((unsigned short *)&first);
        car_preview_draw(0);
    }
    cur_ot = ot;
    if (garage_get_current_car() >= 0) {
        cur_car = garage_get_current_car();
        cur_ot = ot;
        if (((GarageCar *)garage_get_car(cur_car))->dirt == 0) {
            darken_box(cur_ot, (int)&second, 0x60);
            return;
        }
        pulse_box(cur_ot, (int)&second, 0);
    } else {
        darken_box(cur_ot, (int)&second, 0x60);
        return;
    }
}
short carwash_spin = 5;
short carwash_frames = 0;
extern short g_gtmenu_carwash_dirt_level;
extern short g_gtmenu_carwash_dirt_step;

static void carwash_event(MenuEvent *event)
{
    short frames;
    short dirt;

    switch (event->type) {
    case MENU_EVENT_DRAW:
        car_preview_rotate_yaw(carwash_spin);
        frames = carwash_frames;
        if (frames > 0) {
            if ((short)(frames % 22) == 0) {
                menu_play_sfx_gtmenu(SHOP_SFX_CAR_WASH);
            }
            dirt = g_gtmenu_carwash_dirt_level - g_gtmenu_carwash_dirt_step;
            g_gtmenu_carwash_dirt_level = dirt;
            car_preview_set_dirt(dirt);
            carwash_frames--;
        } else {
            carwash_spin = 5;
        }
        carwash_draw(event->param);
        draw_menu_page(event->param);
        break;
    case MENU_EVENT_PAD_PRESS:
        if ((event->buttons & 0x9000) != 0) {
            menu_play_sfx_gtmenu(MENU_SFX_CANCEL);
            carwash_close();
        } else if ((event->buttons & 0x6000) != 0) {
            carwash_command();
        }
        break;
    }
}

static int carwash_has_car(void)
{
    int active;

    active = *(char *)&g_gtmenu_carwash_active_flag;
    return active;
}

short g_gtmenu_carwash_dirt_level = 0;
short g_gtmenu_carwash_dirt_step = 0;
int g_gtmenu_carwash_active_flag = 0;

void carwash_open(void)
{
    GarageCar *car;
    struct CallbackSlot { void (*callback)(MenuEvent *); } *slot;
    void (*previousCallback)(MenuEvent *);

    if (garage_get_current_car() < 0) {
        *(char *)&g_gtmenu_carwash_active_flag = 0;
    } else {
        *(char *)&g_gtmenu_carwash_active_flag = 1;
    }
    slot = (struct CallbackSlot *)&g_gtmenu_active_event_handler;
    previousCallback = slot->callback;
    carwash_spin = 5;
    carwash_frames = 0;
    slot->callback = carwash_event;
    g_gtmenu_carwash_prev_handler = (int)previousCallback;

    car = (GarageCar *)garage_get_car(garage_get_current_car());
    g_gtmenu_carwash_dirt_level = car->dirt;
    g_gtmenu_carwash_dirt_step = g_gtmenu_carwash_dirt_level / 225;
    car_preview_set_dirt(car->dirt);
}
