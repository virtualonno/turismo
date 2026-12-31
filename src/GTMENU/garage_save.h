#ifndef GTMENU_GARAGE_SAVE_H
#define GTMENU_GARAGE_SAVE_H

#include "shop/garage_car.h"
#include "memcard/save_records.h"

/* The game data as written to a memory card. On the card each car's code is
 * stored one higher than in memory. */
typedef struct {
    int elapsed_seconds;
    int credits;
    int game_day;
    char pad_0[0xc];
    short current_car;
    short count;
    int car_prices[100];
    GarageCar cars[100];
    unsigned char owned_parts[0x428];
    SaveRecords records;
    unsigned char options[0x6be4 - 0x6b58];
    unsigned int checksum;
} GarageSave;

#endif
