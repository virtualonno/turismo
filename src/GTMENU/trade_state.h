#ifndef GTMENU_TRADE_STATE_H
#define GTMENU_TRADE_STATE_H

#include "mc_request.h"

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
    union {
        long long value;
        int id;
    } car;
};

/* Trade screen state: step index, active choice boxes, car name, and price totals. */
struct TradeState {
    short delay;
    short option;
    short state;
    MemoryCardRequest mc_req;
    struct TradePageBox boxes[2];
    void *car;
    char name[64];
    struct TradeCosts costs;
};

#endif /* GTMENU_TRADE_STATE_H */
