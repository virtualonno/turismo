#ifndef GTMENU_SAVE_LOAD_STATE_H
#define GTMENU_SAVE_LOAD_STATE_H

/* The save/load screen: mode 0 shows the load pages, any other mode the save pages. */
typedef struct {
    short wait;
    short cursor;
    short mode;
    short page;
    short slot;
    short card[3]; /* card request: channel, state, status */
    short before_checking_gap;
    short checking;
    int box[2][2];
    short ok_sound;
    short cancel_sound;
} SaveLoadState;

typedef struct {
    short channel;
    short state;
    short status;
    short ready_flag;
    short checking;
} SaveLoadCardRequestView;

extern SaveLoadState g_gtmenu_saveload_state;
extern SaveLoadCardRequestView g_gtmenu_saveload_mc_req;

enum {
    SL_PAGE_SLOT_SELECT = 0,
    SL_PAGE_CONFIRM = 1,
    SL_PAGE_OVERWRITE = 2,
    SL_PAGE_TRANSFERRING = 3,
    SL_PAGE_COMPLETE = 4,
    SL_PAGE_FORMATTING = 5,
    SL_PAGE_NO_CARD = 6,
    SL_PAGE_CARD_BROKEN = 7,
    SL_PAGE_UNFORMATTED = 8,
    SL_PAGE_IO_ERROR = 9,
    SL_PAGE_CARD_FULL = 10,
    SL_PAGE_FORMAT_ERROR = 11,
    SL_PAGE_NOT_FOUND = 12
};

#endif
