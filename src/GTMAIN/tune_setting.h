#ifndef TUNE_SETTING_H
#define TUNE_SETTING_H

/* The setup screen's three groups of settings. */
enum TuneCategory {
    TUNE_SUSPENSION,
    TUNE_ENGINE,
    TUNE_AERO
};

enum {
    TUNE_UNIT_NONE = 0,
    TUNE_UNIT_KG_MM = 1,
    TUNE_UNIT_MM = 2,
    TUNE_UNIT_DEG = 3,
    TUNE_UNIT_TILE_15 = 4,
    TUNE_UNIT_LEVEL = 5
};

enum {
    TUNE_ICON_ANIM_NONE = 0,
    TUNE_ICON_ANIM_DOWN = 3,
    TUNE_ICON_ANIM_UP = 4
};

enum {
    TUNE_DIAGRAM_END = -1,
    TUNE_DIAGRAM_PRIMARY = 0,
    TUNE_DIAGRAM_SECONDARY = 1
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

typedef struct {
    signed char sel_spr;
    signed char unsel_spr;
    signed char width;
} TuneIconMenuItem;

typedef struct TuneIconScrollMenu {
    signed char count;
    signed char visible;
    signed char header_align_padding[2];
    TuneIconMenuItem *items;
    TuneMenuSpriteInfo *sprites;
    signed char step_y;
    signed char cursor;
    signed char prev_cursor;
    signed char anim_dir;
    signed char anim_timer;
} TuneIconScrollMenu;

/* Packed-word view of the PitSprite records loaded by load_pit_menu_assets. */
struct TuneSpriteEntry {
    int used_page_u;
    int v_pad;
    int wh;
    int uvclut;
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
