#ifndef TUNE_SETTING_H
#define TUNE_SETTING_H

/* The setup screen's three groups of settings. */
enum TuneCategory {
    TUNE_SUSPENSION,
    TUNE_ENGINE,
    TUNE_AERO
};

/* A setting's load and save routines. */
struct TuneSettingCallbacks {
    void (*read)(void);
    void (*write)(void);
};

/* Each category's first entry in tune_setting_callbacks. */
extern struct TuneSettingCallbacks k_gtmain_setup_suspension_read_cbs[];
extern struct TuneSettingCallbacks k_gtmain_setup_engine_read_cbs[];
extern struct TuneSettingCallbacks k_gtmain_setup_aero_read_cb[];

struct CommandInput {
    char active;
    char pad;
    unsigned short selection[2];
    unsigned short pressed;
};

typedef struct {
    char count;
    char before_cursor_padding[0xc];
    char cursor;
    char prev_cursor;
} MenuCursor;

struct MenuScreen {
    int flags;
    char *title;
    int (*update)();
    int (*draw)();
    int (*init)();
    int (*resume)();
    int screen_id;
};

typedef struct {
    char *label;
    short min;
    short max;
    short value;
    short flags;
    short offset;
    short pad;
} SettingItem;

typedef struct {
    unsigned char f0;
    unsigned char f1;
    unsigned char mid_padding[6];
    int w8;
    int wc;
} TuneMenuSpriteInfo;

struct TuneSpriteEntry {
    int f0;
    int f4;
    int f8;
    int fc;
};

typedef struct {
    signed char used;
    signed char page;
    short u;
    short v;
    short w;
    short h;
    short pad;
    int uvclut;
} PitSprite;

struct TuneViewportCursor {
    unsigned char count, rows, column, phase;
    unsigned char *order;
    void *tiles;
    int step;
    int selection;
};

struct TuneSetupMenuSelection {
    unsigned char value;
    int item;
    unsigned char capped;
};

struct TuneSetupMenuState {
    char active;
    unsigned char style;
    int details;
    char pad[105];
    char selection;
};

typedef struct {
    short x;
    short y;
    signed char spr;
    signed char mode;
} TuneDiagramPartRow;

#endif
