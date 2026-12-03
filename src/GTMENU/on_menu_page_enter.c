#include <stdio.h>

#if defined(VERSION_US) || defined(VERSION_EU)
#define get_race_trophy get_race_trophy
#define bgm_switch bgm_change_west
#define setup_racing_mod_preview setup_racing_mod_preview_west
#ifdef VERSION_EU
#define g_gtmenu_cur_page_id g_gtmenu_eu_cur_page_id
#else
#define g_gtmenu_cur_page_id g_gtmenu_eu_active_event_handler
#endif
#endif

extern unsigned short g_gtmenu_cur_page_id;
void bgm_stop(void);
int get_race_trophy(int);
void bgm_switch(int);
int page_resolve_name(char *);
void page_set_hifi_locked(int);
void setup_racing_mod_preview(short);
int prepare_shop_part_preview();
void used_sell_open(int);
void carwash_open(void);

enum {
    ENTER_PAGE_MAP = 1,
    ENTER_PAGE_HOME = 2,
    ENTER_PAGE_LOADSAVE = 3,
    ENTER_PAGE_LICENSE = 8,
    ENTER_PAGE_GTF = 12,
    ENTER_PAGE_GTF_SPECIAL2 = 19,
    ENTER_PAGE_TEST = 40,
    ENTER_PAGE_WASH = 49,
    ENTER_PAGE_TOYOTA = 50,
    ENTER_PAGE_NISSAN = 54,
    ENTER_PAGE_HONDA = 58,
    ENTER_PAGE_SUBARU = 62,
    ENTER_PAGE_MAZDA = 66,
    ENTER_PAGE_MITSUBISHI = 70,
    ENTER_PAGE_ASTON = 74,
    ENTER_PAGE_TVR = 78,
    ENTER_PAGE_CHRYSLER = 82,
    ENTER_PAGE_CHEVROLET = 86,
    ENTER_PAGE_USED_SELL_FIRST = 100,
    ENTER_PAGE_USED_SELL_LAST = 109,
    ENTER_PAGE_BGM_STOP = 656
};

int on_menu_page_enter(char *name)
{
    int id = page_resolve_name(name);

    page_set_hifi_locked(1);
    if (id >= 165 && id <= 654) {
        prepare_shop_part_preview(id);
        setup_racing_mod_preview((short)id);
        return id;
    }

    switch (id) {
    case ENTER_PAGE_BGM_STOP:
        bgm_stop();
        break;
    case ENTER_PAGE_MAP:
        bgm_switch(1);
        break;
    case ENTER_PAGE_HOME ... ENTER_PAGE_LOADSAVE:
        bgm_switch(0);
        break;
    case ENTER_PAGE_LICENSE:
    case ENTER_PAGE_GTF:
    case ENTER_PAGE_TEST:
#if defined(VERSION_US) || defined(VERSION_EU)
        bgm_switch(3);
#else
        bgm_switch(2);
#endif
        break;
    case ENTER_PAGE_GTF_SPECIAL2:
#if defined(VERSION_US) || defined(VERSION_EU)
        printf("CHECK result GT_I_CUP = %d\n", get_race_trophy(3));
#endif
        if (get_race_trophy(3) == 1) {
            page_set_hifi_locked(0);
        }
        break;
    case ENTER_PAGE_ASTON:
        bgm_switch(4);
        break;
    case ENTER_PAGE_CHRYSLER:
        bgm_switch(5);
        break;
    case ENTER_PAGE_TVR:
        bgm_switch(7);
        break;
    case ENTER_PAGE_CHEVROLET:
        bgm_switch(12);
        break;
    case ENTER_PAGE_TOYOTA:
        bgm_switch(11);
        break;
    case ENTER_PAGE_NISSAN:
        bgm_switch(13);
        break;
    case ENTER_PAGE_SUBARU:
        bgm_switch(8);
        break;
    case ENTER_PAGE_HONDA:
        bgm_switch(9);
        break;
    case ENTER_PAGE_MITSUBISHI:
        bgm_switch(6);
        break;
    case ENTER_PAGE_MAZDA:
        bgm_switch(10);
        break;
    case ENTER_PAGE_USED_SELL_FIRST ... ENTER_PAGE_USED_SELL_LAST:
        used_sell_open(g_gtmenu_cur_page_id);
        break;
    case ENTER_PAGE_WASH:
#if defined(VERSION_US) || defined(VERSION_EU)
        bgm_switch(2);
#else
        bgm_switch(3);
#endif
        carwash_open();
        break;
    }
    return id;
}
