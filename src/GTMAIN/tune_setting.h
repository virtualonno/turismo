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
    unsigned short selection[2];
    unsigned short pressed;
};

typedef struct {
    char count;
    char pad_01[0xc];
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
} SettingItem;

typedef struct {
    unsigned char used;
    unsigned char page;
    unsigned char pad_02[6];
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
    unsigned char pad_0[2];
    short w;
    short h;
    int uvclut;
} PitSprite;

struct TuneViewportCursor {
    unsigned char count, rows, column, phase;
    unsigned char *order;
    void *tiles;
    signed char step;
    signed char cursor;
    signed char prev_cursor;
    signed char anim_dir;
    int selection;
};

struct TuneSettingSelection {
    unsigned char count;
    unsigned char selected;
    SettingItem *items;
    unsigned char visible;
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
    char pad_08[105];
    char selection;
};

typedef struct {
    short x;
    short y;
    signed char spr;
    signed char mode;
} TuneDiagramPartRow;

extern SettingItem g_gtmain_slider_downforce[];
extern SettingItem g_gtmain_slider_spring_rate[];
extern SettingItem g_gtmain_slider_ride_height[];
extern SettingItem g_gtmain_slider_damper[];
extern SettingItem g_gtmain_slider_camber[];
extern SettingItem g_gtmain_slider_stabilizer[2];
extern SettingItem g_gtmain_slider_brake_balance[];
extern SettingItem g_gtmain_slider_turbo_boost;
extern struct TuneSpriteEntry g_gtmain_tuning_digit_and_cursor_sprites[];
extern struct TuneSpriteEntry g_gtmain_frontend_icon_sprites[];
extern struct TuneSpriteEntry g_gtmain_tune_diagram_sprites[];
extern PitSprite g_gtos_tune_tab_icon_sprs[];
extern TuneMenuSpriteInfo g_gtmain_tune_part_preview_sprites[];

struct PartSlotState;
struct PartLabel;
extern void tune_part_groups_refresh(void);
extern void tune_populate_part_slots(struct PartSlotState *state, struct PartLabel *slots, int slotCount, int category);

#endif
