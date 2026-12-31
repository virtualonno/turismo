#ifndef GTMENU_RECORDS_H
#define GTMENU_RECORDS_H

#include "graphics/screen_rect.h"

typedef struct ShopPartScreenPointXY {
    short x;
    short y;
} ShopPartScreenPointXY;

typedef union ShopPartScreenPoint {
    ShopPartScreenPointXY s;
    int raw;
} ShopPartScreenPoint;

typedef struct ShopPartScreenBox {
    ShopPartScreenPoint tl;
    ShopPartScreenPoint br;
} ShopPartScreenBox;

typedef union ShopPartRect {
    ScreenRect s;
    int w[2];
} ShopPartRect;

typedef struct DealerListZeroPad {
    int a;
    int b;
} DealerListZeroPad;

typedef struct PointerPos {
    short x;
    short y;
} PointerPos;

typedef struct MenuIconCoord {
    short x;
    short y;
} MenuIconCoord;

typedef struct SaveLoadOptionBox {
    int a;
    int b;
} SaveLoadOptionBox;

#endif
