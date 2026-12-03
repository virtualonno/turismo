#include "gt_crt.h"
#include "page_widget.h"
#include "gtmenu_internal.h"

typedef struct {
    unsigned char before_count_padding[90];
    short count;
    int ids[100];
    unsigned char cars[100][96];
} TradeGarageState;

typedef struct {
    int lead_reserved;
    void *car;
    unsigned char before_cost_padding[64];
    long long cost1;
    union {
        long long cost2;
        int id;
    } u50;
} TradeShopSelection;

extern TradeShopSelection g_gtmenu_trade_selected_car;

#ifdef VERSION_US
int credits_get(void);
void credits_set(int);
#else
#endif

int trade_buy_car(void)
{
    int idx = g_gtmenu_garage_car_count;
    TradeGarageState *g = &g_gtmenu_gtos_player_state;
    long long money;
    long long cost;

    if (idx >= 100) {
        return 7;
    }
#ifdef VERSION_US
    money = (long long)credits_get() * 100;
#else
    money = (long long)credits_get() * 100;
#endif
    cost = g_gtmenu_trade_selected_car.cost1 + g_gtmenu_trade_selected_car.u50.cost2;
    if (money < cost) {
        return 6;
    }
#ifdef VERSION_US
    credits_set((int)__divdi3(money - cost, 100));
#else
    credits_set((int)__divdi3(money - cost, 100));
#endif
    g->ids[idx] = g_gtmenu_trade_selected_car.u50.id;
    crt_memcpy(g->cars[idx], g_gtmenu_trade_selected_car.car, 96);
    parts_mark_traded_owned(g_gtmenu_trade_selected_car.car);
    g->count++;
    return 5;
}

#ifdef VERSION_EU
struct TradePageBox g_trade_pair_0[2] = { { 0x012e008b, 0x01970105 }, { 0x012a0165, 0x019801eb } };
struct TradePageBox g_trade_pair_1[2] = { { 0x01300101, 0x01940171 }, { 0x01300101, 0x01940171 } };
#else
struct TradePageBox g_trade_pair_0[2] = { { 0x011e008b, 0x01870105 }, { 0x011a0165, 0x018801eb } };
struct TradePageBox g_trade_pair_1[2] = { { 0x01200101, 0x01840171 }, { 0x01200101, 0x01840171 } };
#endif
static const char g_trade_htm_0[];
static const char g_trade_htm_1[];
static const char g_trade_htm_2[];
static const char g_trade_htm_3[];
static const char g_trade_htm_4[];
static const char g_trade_htm_5[];
static const char g_trade_htm_6[];
static const char g_trade_htm_7[];
static const char g_trade_htm_8[];
static const char g_trade_htm_9[];
static const char g_trade_htm_10[];
static const char g_trade_htm_11[];
static const char g_trade_htm_12[];
static const char g_trade_htm_13[];
struct TradePageEntry g_gtmenu_trade_page_table[15] = {
    { (char *)g_trade_htm_0, g_trade_pair_0 },
    { (char *)g_trade_htm_0, g_trade_pair_0 },
    { (char *)g_trade_htm_1, g_trade_pair_0 },
    { (char *)g_trade_htm_2, g_trade_pair_0 },
    { (char *)g_trade_htm_3, g_trade_pair_0 },
    { (char *)g_trade_htm_4, g_trade_pair_0 },
    { (char *)g_trade_htm_5, g_trade_pair_0 },
    { (char *)g_trade_htm_6, g_trade_pair_0 },
    { (char *)g_trade_htm_7, g_trade_pair_1 },
    { (char *)g_trade_htm_8, g_trade_pair_0 },
    { (char *)g_trade_htm_9, g_trade_pair_0 },
    { (char *)g_trade_htm_10, g_trade_pair_0 },
    { (char *)g_trade_htm_11, g_trade_pair_0 },
    { (char *)g_trade_htm_12, g_trade_pair_0 },
    { (char *)g_trade_htm_13, g_trade_pair_0 },
};
struct PulseState g_gtmenu_trade_pulse_state = { 5, 100, -1 };
asm("\t.globl\tg_gtmenu_trade_pulse_phase\ng_gtmenu_trade_pulse_phase = g_gtmenu_trade_pulse_state + 1\n");
int scroll_list_render_gtmenu(int ot, int widget);

void trade_draw_list_widget(int ot, PageWidget *element)
{
    ScrollList *list_handle;

    list_handle = element->list;
    if (list_handle != 0) {
        scroll_list_render_gtmenu(ot, list_handle);
    }
}

static const char g_trade_htm_13[16] = "trade-nocar.htm";
static const char g_trade_htm_12[20] = "trade-nodata.htm";
static const char g_trade_htm_11[24] = "trade-incorrectdata.htm";
static const char g_trade_htm_10[16] = "trade-error.htm";
static const char g_trade_htm_9[20] = "trade-unformat.htm";
static const char g_trade_htm_8[20] = "trade-cardbreak.htm";
static const char g_trade_htm_7[20] = "trade-nocard.htm";
static const char g_trade_htm_6[16] = "trade-full.htm";
static const char g_trade_htm_5[16] = "trade-money.htm";
static const char g_trade_htm_4[16] = "trade-buy.htm";
static const char g_trade_htm_3[20] = "trade-buy-conf.htm";
static const char g_trade_htm_2[16] = "trade-info.htm";
static const char g_trade_htm_1[20] = "trade-loading.htm";
static const char g_trade_htm_0[12] = "trade.htm";
