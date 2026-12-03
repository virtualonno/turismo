#ifndef GTMENU_TRADE_STATE_H
#define GTMENU_TRADE_STATE_H

struct TradePageBox {
    int a;
    int b;
};

struct TradePageEntry {
    char *name;
    struct TradePageBox *pairs;
};

struct TradeCosts {
    long long parts;
    long long car;
};

/* Trade screen state: step index, active choice boxes, car name, and price totals. */
struct TradeState {
    short delay;
    short option;
    short state;
    short after_state_padding;
    int before_boxes_padding;
    struct TradePageBox boxes[2];
    char after_boxes_padding[4];
    char name[64];
    struct TradeCosts costs;
};

extern struct TradeState g_gtmenu_trade_input_delay;

#endif /* GTMENU_TRADE_STATE_H */
