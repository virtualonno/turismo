#ifndef GTMAIN_RECORD_STORE_H
#define GTMAIN_RECORD_STORE_H

struct RecordStore {
    short current;
    short count;
    int car_prices[100];
    char records[0x6a08]; /* 96-byte records */
    unsigned char mode;
};

extern struct RecordStore g_gtmain_garage_record_store;

#endif
