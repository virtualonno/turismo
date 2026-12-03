#include "setting_slider.h"
#include "gtmain_internal.h"
#include "menu_scroll.h"
#include "tune_setting.h"
#include "race_font.h"

/* Puts the setting slider list back on its first setting. */

void setting_slider_reset(SettingSliderList *menu)
{
    menu->cursor = 0;
    menu->prev_cursor = 0;
    menu->scroll_dir = SLIDER_SCROLL_NONE;
}

void menu_set_fade_speed(int value);
int menu_step_cursor(unsigned short buttons, int value, int count, int dec_mask, int inc_mask, int sound, int wrap);

struct MenuSetting {
    int label;
    short min;
    short max;
    short value;
    short reserved[3];
};

struct SettingsMenu {
    char count;
    char selected;
    char reserved[2];
    struct MenuSetting *settings;
    char pad;
    char previous;
};

struct SettingsInput {
    unsigned short unused;
    unsigned short held;
    unsigned short buttons;
    unsigned short unused2;
    unsigned short repeat;
};

int setting_slider_input(struct SettingsMenu *menu, struct SettingsInput *input)
{
    int result = -1;
    int changed = 0;
    struct MenuSetting *setting;
    int step;
    unsigned short buttons;
    int min, max, value;
    unsigned short held;

    value = menu->selected;
    setting = &menu->settings[value];
    menu->previous = value;
    buttons = input->buttons;
    step = 0;
    if (buttons & 0x6000) {
        result = -3;
    } else if (buttons & 0x9000) {
        result = -2;
    } else {
        min = setting->min;
        max = setting->max;
        value = setting->value;
        if (max - min > 0) {
            menu_set_fade_speed(2);
            buttons = input->buttons | input->repeat;
            held = input->held;
            if (held & 0x400) {
                step = 1;
                if (held & 0x80)
                    step = 10;
            } else if (buttons & 0x80) {
                step = 1;
            }
            value -= step;
            if (value < min)
                value = min;
            changed += step;
            step = 0;
            if (held & 0x800) {
                step = 1;
                if (held & 0x20)
                    step = 10;
            } else if (buttons & 0x20) {
                step = 1;
            }
            value += step;
            if (value > max)
                value = max;
            changed += step;
            setting->value = value;
        }
        if (changed == 0) {
            value = menu->selected;
            buttons = input->buttons | input->repeat;
            menu->selected = menu_step_cursor(buttons, value, menu->count, 0x10, 0x40, 0, 0);
        }
    }
    return result;
}

typedef union {
    struct { short left, top, right, bottom; } edge;
    unsigned int words[2];
} MeterRect;

extern char k_gtos_front_icon7_tpage;
extern unsigned int k_gtos_front_icon7_wh, k_gtos_front_icon7_uv;
extern int font_text_width_spaced(int face, char *text, int spacing);
extern int draw_spaced_text(int ot, int x, int y, int text, int spacing);
extern void font_set_tint(unsigned int rgb);
extern void *draw_rect_poly(unsigned int *ot, unsigned int *rect, unsigned int color);
extern void *add_tpage_prim(unsigned int *, unsigned short);
extern void *draw_rect_outline(void *ot, const void *rect, unsigned int color);
extern void *add_sprite_prim(unsigned int *, unsigned int, unsigned int, unsigned int, unsigned int);

static __inline__ void SetMeterRect(MeterRect *rect, short left, short top, short right, short bottom)
{
    rect->edge.left = left;
    rect->edge.top = top;
    rect->edge.right = right;
    rect->edge.bottom = bottom;
}

void setting_slider_row_draw(unsigned int *ot, short *meter, int x, int y, int intensity, int shaded)
{
    MeterRect left, right, bar, rect;
    const char *label;
    int value, range, pos, low, high;
    unsigned int fill = 0;
    unsigned int outline;
    int shade;
    int t;
    unsigned int gray;

    /* meter is a SettingSlider (setting_slider.h) read as shorts; kept: through the
       record the label load falls behind the rect stores and the bytes differ. */
    label = *(char **)meter;
    SetMeterRect(&rect, x, y + 17, x + 71, y + 22);
    left = rect;
    SetMeterRect(&rect, x + 72, y, x + 287, y + 22);
    right = rect;
    high = meter[3];
    low = meter[2];
    value = meter[4];
    range = high - low;
    outline = 0;
    if (range > 0) {
        pos = (value - low) * 79 / range;
        t = pos + 189;
        SetMeterRect(&rect, x + t, y + 12, x + t + 2, y + 17);
        bar = rect;
        t = menu_palette_color(3, intensity);
        outline = 1;
        draw_rect_poly(ot, &bar, t);
    }
    shade = intensity >> 1;
    if (outline) {
        gray = (unsigned char)shade;
        add_sprite_prim(ot + 1, (unsigned short)(x + 166) | ((y + 4) << 16), k_gtos_front_icon7_uv, k_gtos_front_icon7_wh, gray | (gray << 8) | (gray << 16) | 0x1000000);
        add_tpage_prim(ot + 1, (char)(k_gtos_front_icon7_tpage | 32) | 512);
    }
    if (!shaded) {
        outline = menu_gray_color(intensity);
        shade = menu_gray_color(shade);
    } else {
        shade = menu_pulse_channel(PULSE_CH_R, intensity);
        shade = (unsigned char)(shade >> 1);
        if (outline) {
            outline = menu_pulse_channel(PULSE_CH_R, intensity);
            outline &= 0xff;
            SetMeterRect(&rect, x + 190, y + 14, x + 269, y + 15);
            bar = rect;
            draw_rect_poly(ot, &bar, outline);
        }
        fill = menu_palette_color(4, intensity >> 2);
        draw_rect_poly(ot + 1, &left, fill);
        draw_rect_poly(ot + 1, &right, fill);
        outline = menu_palette_color(4, intensity);
    }
    tune_value_sprites_draw(ot, x + 134, y + 3, intensity, value - meter[6], ((char *)meter)[10], ((unsigned char *)meter)[11] >> 4);
    t = (font_text_width_spaced(2, (int)label, 0) >> 1) - 36;
    pos = x - t;
    font_set_tint(shade);
    draw_spaced_text((int)ot, pos, y, (int)label, 0);
    SetMeterRect(&rect, x + 1, y + 18, x + 286, y + 21);
    bar = rect;
    draw_rect_poly(ot, &bar, fill);
    draw_rect_outline(ot, &left, outline);
    draw_rect_outline(ot, &right, outline);
}

/* Draws the tune screen's setting sliders: the window of visible rows around the cursor,
   sliding a row in and the other out when the cursor moves the window. */

int menu_palette_color(int index, int level);
void draw_arrow_up(int ot, int x, int y, int color);
void draw_arrow_down(int ot, int x, int y, int color);
void font_set_face(int font);
void font_set_mode(int mode);

void setting_slider_list_draw(unsigned int *ot, SettingSliderList *list, int x, int top, int unused, int shade)
{
    int cursor;
    int leaving;
    int entering;
    int y;
    int rows;
    int half;
    int start;
    int end;
    int count;
    int prev_start;
    int timer;
    int color;
    int row_shade;
    SettingSlider *item;

    leaving = 0;
    entering = 0;
    font_set_mode(0);
    font_set_face(RACE_FONT_12);
    y = top;
    rows = list->visible;
    cursor = list->cursor;
    half = rows / 2;
    start = cursor - half;
    if (start < 0) {
        start = 0;
    }
    count = list->count;
    if (start + rows > count) {
        start = count - rows;
    }
    prev_start = list->prev_cursor - half;
    end = start + rows;
    if (prev_start < 0) {
        prev_start = 0;
    }
    if (prev_start + rows > count) {
        prev_start = count - rows;
    }
    if (start != prev_start) {
        if (prev_start < start) {
            list->scroll_dir = SLIDER_SCROLL_FORWARD;
        } else {
            list->scroll_dir = SLIDER_SCROLL_BACK;
        }
        list->scroll_timer = 8;
    }
    if (list->scroll_dir != SLIDER_SCROLL_NONE) {
        list->scroll_timer--;
        timer = list->scroll_timer;
        if (timer <= 0) {
            list->scroll_dir = SLIDER_SCROLL_NONE;
            list->scroll_timer = 0;
        } else {
            switch (list->scroll_dir) {
            case SLIDER_SCROLL_FORWARD:
                start--;
                y -= (8 - timer) * 3;
                leaving = start;
                entering = end - 1;
                break;
            case SLIDER_SCROLL_BACK:
                end++;
                y -= timer * 3;
                entering = start;
                leaving = end - 1;
                break;
            }
        }
    }
    prev_start = top;
    row_shade = prev_start + rows * 24;
    if (blink_on != 0) {
        color = menu_palette_color(2, shade);
        if (start != 0) {
            draw_arrow_up((int)ot, x + 36, prev_start - 8, color);
        }
        if (end != list->count) {
            draw_arrow_down((int)ot, x + 36, row_shade + 8, color);
        }
        add_tpage_prim(ot, 0x220);
    }
    item = &list->items[start];
    for (; start < end; start++, item++) {
        row_shade = shade;
        if (list->scroll_dir != SLIDER_SCROLL_NONE) {
            if (start == leaving) {
                row_shade = (list->scroll_timer * 255) / 8;
            } else if (start == entering) {
                row_shade = 255 - (list->scroll_timer * 255) / 8;
            }
        }
        prev_start = (start == cursor);
        setting_slider_row_draw(ot, (short *)item, x, (short)y, row_shade, prev_start);
        y += 24;
    }
}

extern struct GTScreenDescriptor g_gtmain_menu_exit_screen_desc;
struct ReplayMenuItem {
    int flags;
    char *label;
};
int demo_replay_input(void);
int demo_replay_init(void);
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_rpl_lbl_0[], g_rpl_lbl_1[], g_rpl_lbl_2[], g_rpl_lbl_3[], g_rpl_lbl_4[], g_rpl_title[];
extern unsigned char g_rpl_desc_0[], g_rpl_desc_1[], g_rpl_desc_2[], g_rpl_desc_3[], g_rpl_desc_4[];
#else
struct TheaterDemoAndTitles {
    char demo_desc[28];
    char quick_arcade[16];
    char maker_selection[16];
    char machine_selection[20];
    char course_selection[20];
    char clear_information[20];
    char starting_grid[16];
    char battle_grid[12];
};
extern char g_rpl_lbl_0[], g_rpl_lbl_1[], g_rpl_lbl_2[], g_rpl_lbl_3[], g_rpl_lbl_4[], g_rpl_title[];
extern char k_gtmain_theater_desc_watch_replay[24];
extern char k_gtmain_theater_desc_rename_replay[40];
extern char k_gtmain_theater_desc_delete_replay[32];
extern struct TheaterDemoAndTitles k_gtmain_theater_desc_demo_and_titles;
extern char k_gtmain_theater_desc_exit[16];
#endif
static struct MenuScreen g_gtmain_demo_replay_menu_screen;
#if defined(VERSION_US) || defined(VERSION_EU)
unsigned char *k_gtmain_replay_theater_desc_table[5] = {
    g_rpl_desc_0, g_rpl_desc_1, g_rpl_desc_2, g_rpl_desc_3, g_rpl_desc_4,
};
#else
unsigned char *k_gtmain_replay_theater_desc_table[5] = {
    (unsigned char *)k_gtmain_theater_desc_watch_replay,
    (unsigned char *)k_gtmain_theater_desc_rename_replay,
    (unsigned char *)k_gtmain_theater_desc_delete_replay,
    (unsigned char *)k_gtmain_theater_desc_demo_and_titles.demo_desc,
    (unsigned char *)k_gtmain_theater_desc_exit,
};
#endif
static struct ReplayMenuItem g_gtmain_replay_theater_menu_items[5] = {
    { 0x050c, (char *)g_rpl_lbl_0 },
    { 0x000c, (char *)g_rpl_lbl_1 },
    { 0x040c, (char *)g_rpl_lbl_2 },
    { 0x170c, (char *)g_rpl_lbl_3 },
    { 0x020c, (char *)g_rpl_lbl_4 },
};
static struct ScrollMenu g_gtmain_replay_theater_scroll_menu = {
    5, 0, 5, 8,
    (struct ScrollMenuItem *)g_gtmain_replay_theater_menu_items,
    1, 14, 5, 1, 0, 0, 0,
};
#if defined(VERSION_US) || defined(VERSION_EU)
extern char arcade_theater_title[];
#define THEATER_TITLE arcade_theater_title
#else
extern char replay_theater_title[];
#define THEATER_TITLE replay_theater_title
#endif
static int replay_theater_input(void);
static int replay_theater_draw(int, int, int, int, int);
static int replay_theater_init(void);
int menu_screen_noop(void);
static struct MenuScreen replay_theater_screen = {
    0x200, THEATER_TITLE, replay_theater_input, replay_theater_draw, replay_theater_init, menu_screen_noop, 15,
};

#if !defined(VERSION_US) && !defined(VERSION_EU)
/* Japanese theater dialog and action captions, in original string order. */
char k_gtmain_arcade_str_exit_now[12] = "Exit Now ?";
char k_gtmain_arcade_str_yes_top_menu[16] = "Yes > Top Menu";
char k_gtmain_arcade_str_no_quick_arcade[20] = "No > Quick Arcade";
char k_gtmain_arcade_str_yes_quick_arcade[20] = "Yes > Quick Arcade";
char k_gtmain_arcade_str_no_single_race[20] = "No > Single Race";
char k_gtmain_arcade_str_no_time_attack[20] = "No > Time Attack";
char g_rpl_title[16] = "Demonstration";
char g_rpl_lbl_3[20] = "Demonstration ...";
char k_gtmain_theater_str_load_replay[12] = "Load Replay";
char k_gtmain_theater_str_edit_title[20] = "Edit Replay Title";
char k_gtmain_theater_str_copy_video[12] = "Copy Video";
char k_gtmain_theater_str_delete_replay[16] = "Delete Replay";
char g_rpl_lbl_0[16] = "Load Replay ...";
char g_rpl_lbl_1[24] = "Edit Replay Title ...";
char k_gtmain_theater_str_copy_video_ellipsis[16] = "Copy Video ...";
char g_rpl_lbl_2[20] = "Delete Replay ...";
char k_gtmain_theater_str_create_folder[20] = "Create Video Folder";
char k_gtmain_theater_str_resize_folder[20] = "Resize Video Folder";
char k_gtmain_theater_str_delete_folder[20] = "Delete Video Folder";

/* Replay Theater descriptions use Japanese text encoding. */
char k_gtmain_theater_desc_watch_replay[24] =
    "\245\352\245\327\245\354\245\244\244\362\264\325\276\336\244\267\244\336\244\271"
    "\241\243";

char k_gtmain_theater_desc_rename_replay[40] =
    "\245\352\245\327\245\354\245\244\245\325\245\241\245\244\245\353\244\316\314\276"
    "\301\260\244\362\312\321\271\271\244\267\244\336\244\271\241\243";

char k_gtmain_theater_desc_delete_replay[32] =
    "\245\352\245\327\245\354\245\244\245\325\245\241\245\244\245\353\244\362\272\357"
    "\275\374\244\267\244\336\244\271\241\243";

char k_gtmain_theater_desc_exit[16] =
    "\275\252\316\273\244\267\244\336\244\271\241\243";

struct TheaterDemoAndTitles k_gtmain_theater_desc_demo_and_titles = {
    "\245\307\245\342\245\327\245\354\245\244\244\362\272\306\300\270\244\267\244\336"
    "\244\271\241\243",
    "Quick Arcade",
    "Maker Selection",
    "Machine Selection",
    "Course Selection",
    "Clear Information",
    "Starting Grid",
    "Battle Grid",
};

char replay_theater_title[16] = "Replay Theater";
char k_gtmain_arcade_str_option[8] = "Option";
char k_gtmain_arcade_str_goodies[8] = "Goodies";
char k_gtmain_arcade_str_class[8] = "Class";
char k_gtmain_arcade_str_max_speed[12] = "Max Speed";
char k_gtmain_arcade_str_acceleration[16] = "Acceleration";
char k_gtmain_arcade_str_handling[12] = "Handling";
char k_gtmain_arcade_str_setting_type[16] = "Setting type";
char k_gtmain_arcade_str_drift[8] = "Drift";
char k_gtmain_arcade_str_racing[8] = "Racing";
char k_gtmain_arcade_str_gear_type[12] = "Gear Type";
char k_gtmain_arcade_str_gear_at[4] = "AT";
char k_gtmain_arcade_str_gear_mt[4] = "MT";
char k_gtmain_course_str_grand_valley[16] = "GRAND VALLEY";
char k_gtmain_course_str_grand_valley_east_long[28] = "GRAND VALLEY -East Section-";
char k_gtmain_course_str_grand_valley_east_short[20] = "GRAND VALLEY -East-";
char k_gtmain_course_str_autumn_ring[12] = "AUTUMN RING";
char k_gtmain_course_str_ssr11[24] = "SPECIAL STAGE ROUTE 11";
char k_gtmain_course_str_ssr5_long[24] = "SPECIAL STAGE ROUTE 5";
char k_gtmain_course_str_csr5_long[24] = "CLUBMAN STAGE ROUTE 5";
char k_gtmain_course_str_ssr5_short[20] = "SPECIAL STAGE R5";
char k_gtmain_course_str_csr5_short[20] = "CLUBMAN STAGE R5";
char k_gtmain_course_str_high_speed_ring[16] = "HIGH SPEED RING";
char k_gtmain_course_str_deep_forest[12] = "DEEP FOREST";
char k_gtmain_course_str_trial_mountain[16] = "TRIAL MOUNTAIN";
char k_gtmain_arcade_str_total_record[16] = "TOTAL RECORD";
char k_gtmain_arcade_str_fastest_lap[12] = "FASTEST LAP";
char k_gtmain_arcade_str_1p_select[16] = "1 PLAYER SELECT";
char k_gtmain_arcade_str_2p_select[16] = "2 PLAYER SELECT";
char k_gtmain_arcade_str_no_record[12] = "No Record";
char k_gtmain_maker_str_honda[8] = "HONDA";
char k_gtmain_maker_str_subaru[8] = "SUBARU";
char k_gtmain_maker_str_toyota[8] = "TOYOTA";
char k_gtmain_maker_str_nissan[8] = "NISSAN";
char k_gtmain_maker_str_mazda[8] = "MAZDA";
char k_gtmain_maker_str_mitsubishi[12] = "MITSUBISHI";
char k_gtmain_str_maker_aston_martin[16] = "ASTON MARTIN";
char k_gtmain_str_maker_chevrolet[12] = "CHEVROLET";
char k_gtmain_str_maker_chrysler[12] = "CHRYSLER";
char k_gtmain_str_maker_tvr[4] = "TVR";
char k_gtmain_str_opt_configuration[16] = "Configuration";
char k_gtmain_str_opt_configuration_1[16] = "Configuration 1";
char k_gtmain_str_opt_machine_status[16] = "Machine Status";
char k_gtmain_str_opt_tire_damage[12] = "Tire Damage";
char k_gtmain_str_opt_laps[8] = "Laps";
char k_gtmain_str_opt_handicap[12] = "Handicap";
char k_gtmain_str_opt_sound[8] = "Sound";
char k_gtmain_str_opt_music[8] = "Music";
char k_gtmain_str_opt_effect[8] = "Effect";
char k_gtmain_str_opt_analog_controller[20] = "Analog Controller";
char k_gtmain_str_opt_vibration[12] = "Vibration";
char k_gtmain_str_opt_configuration_2[16] = "Configuration 2";
char k_gtmain_str_opt_view_status[12] = "View Status";
char k_gtmain_str_opt_view_position[16] = "View Position";
char k_gtmain_str_opt_chase_view[12] = "Chase View";
char k_gtmain_str_opt_course_map[12] = "Course Map";
char k_gtmain_str_opt_view_volume[12] = "View Volume";
char k_gtmain_str_opt_wide[8] = "Wide";
char k_gtmain_str_opt_narrow[8] = "Narrow";
char k_gtmain_str_opt_normal[8] = "Normal";
char k_gtmain_str_opt_tight[8] = "Tight";
char k_gtmain_str_opt_loose[8] = "Loose";
char k_gtmain_str_opt_chase[8] = "Chase";
char k_gtmain_str_opt_none[8] = "None";
char k_gtmain_str_opt_slow[8] = "Slow";
char k_gtmain_str_opt_fast[8] = "Fast";
char k_gtmain_str_opt_off[4] = "Off";
char k_gtmain_str_opt_on[4] = "On";
char k_gtmain_str_opt_low[4] = "Low";
char k_gtmain_str_opt_high[8] = "High";
char k_gtmain_str_opt_driver[8] = "Driver";
char k_gtmain_str_opt_view_change[12] = "View Change";
char k_gtmain_str_opt_start_dpad_prompt[40] = "START+DIRECTIONAL BUTTON to Input It";
char k_gtmain_str_opt_default[8] = "Default";
char k_gtmain_str_opt_player_1p[4] = "1P";
char k_gtmain_str_opt_player_2p[4] = "2P";
char k_gtmain_str_opt_digital[8] = "Digital";
char k_gtmain_str_opt_check_key_response[20] = "Check Key Response";
char k_gtmain_str_opt_center[8] = "Center";
char k_gtmain_str_opt_margin[8] = "Margin";
char k_gtmain_str_opt_min[4] = "Min";
char k_gtmain_str_opt_max[4] = "Max";
char k_gtmain_str_opt_handle[8] = "Handle";
char k_gtmain_str_opt_rear_view[12] = "Rear View";
char k_gtmain_str_opt_back[8] = "Back";
char k_gtmain_str_opt_side_brake[12] = "Side Brake";
char k_gtmain_str_opt_shift_up[12] = "Shift Up";
char k_gtmain_str_opt_shift_down[12] = "Shift Down";
char k_gtmain_str_opt_key_configuration[20] = "Key Configuration";
char k_gtmain_str_opt_analog_setting_1p[20] = "Analog Setting 1P";
char k_gtmain_str_opt_analog_setting_2p[20] = "Analog Setting 2P";
char k_gtmain_str_opt_push_r_button_prompt[32] = "Push R BUTTON to Set Position";
char k_gtmain_str_opt_not_available[16] = "Not Available";

/* Analog controller prompts use the Japanese text encoding. */
char k_gtmain_str_cal_steer_full_turn_jp[48] =
    "\245\317\245\363\245\311\245\353\244\362\272\307\302\347\244\313\300\332\244\303"
    "\244\306\243\322\245\334\245\277\245\363\244\362\262\241\244\267\244\306\262\274"
    "\244\265\244\244\241\243";
char k_gtmain_str_cal_steer_opposite_turn_jp[48] =
    "\310\277\302\320\312\375\270\376\244\330\272\307\302\347\244\313\300\332\244\303"
    "\244\306\243\322\245\334\245\277\245\363\244\362\262\241\244\267\244\306\262\274"
    "\244\265\244\244\241\243";
char k_gtmain_str_cal_steer_center_jp[28] =
    "\245\271\245\306\245\242\244\316\303\346\277\264\244\362\267\350\304\352\244\267"
    "\244\336\244\271\241\243";
char k_gtmain_str_cal_steer_deadzone_jp[32] =
    "\245\271\245\306\245\242\244\316\241\311\315\267\244\323\241\311\244\362\267\350"
    "\304\352\244\267\244\336\244\271\241\243";
char k_gtmain_str_cal_steer_lock_jp[36] =
    "\245\271\245\306\245\242\244\316\245\355\245\303\245\257\260\314\303\326\244\362"
    "\267\350\304\352\244\267\244\336\244\271\241\243";
char k_gtmain_str_cal_accel_deadzone_jp[36] =
    "\245\242\245\257\245\273\245\353\244\316\241\311\315\267\244\323\241\311\244\362"
    "\267\350\304\352\244\267\244\336\244\271\241\243";
char k_gtmain_str_cal_accel_lock_jp[36] =
    "\245\242\245\257\245\273\245\353\244\316\245\355\245\303\245\257\260\314\303\326"
    "\244\362\267\350\304\352\244\267\244\336\244\271\241\243";
char k_gtmain_str_cal_brake_deadzone_jp[36] =
    "\245\326\245\354\241\274\245\255\244\316\241\311\315\267\244\323\241\311\244\362"
    "\267\350\304\352\244\267\244\336\244\271\241\243";
char k_gtmain_str_cal_brake_lock_jp[36] =
    "\245\326\245\354\241\274\245\255\244\316\245\355\245\303\245\257\260\314\303\326"
    "\244\362\267\350\304\352\244\267\244\336\244\271\241\243";
char k_gtmain_str_cal_finish_jp[16] =
    "\275\252\316\273\244\267\244\336\244\271\241\243";
char k_gtmain_str_opt_question_mark[4] =
    "\077";
char k_gtmain_str_goodies_arcade_ending_movie[28] =
    "\101\162\143\141\144\145\040\115\157\144\145\040\105\156\144\151\156\147\040\115"
    "\157\166\151\145";
char k_gtmain_str_goodies_gt_hifi[12] =
    "\107\124\040\110\151\055\106\151";
char k_gtmain_str_opt_press_cancel_button[20] =
    "\120\162\145\163\163\040\103\141\156\143\145\154\040\102\165\164\164\157\156";
#endif

void menu_play_sfx(int sfx_id);
void kanji_enable(void);
void menu_bgm_poll(void);
void mc_prepare_replay_save(int replay_size, int replay_op, int car_id, int course, int run_mode, int exec_mode, int mode_detail, int best_time, int vsync_func, int draw_func);
void menu_bgm_play(int song_id);
void draw_replay_picture(int ot, int x, int y, int r, int g, int b);

static void replay_theater_bg_draw(int x, int y, int z, int size)
{
    size >>= 1;
    draw_replay_picture(x + 8000, y, z, size, size, size);
    menu_bgm_poll();
}

enum {
    THEATER_ROW_LOAD = 0,
    THEATER_ROW_RENAME = 1,
    THEATER_ROW_DELETE = 2,
    THEATER_ROW_DEMO = 3,
    THEATER_ROW_EXIT = 4
};

static int replay_theater_input(void)
{
    int result;
    char *arg = (char *)g_gtmain_menu_runner_ptr;

    menu_bgm_poll();
    result = 0;
    if (*arg) {
        kanji_enable();
        switch (scroll_menu_input(&g_gtmain_replay_theater_scroll_menu, (unsigned short *)(arg + 2))) {
        case THEATER_ROW_EXIT:
        case SCROLL_MENU_CANCEL:
            menu_play_sfx(2);
            result = 1;
            break;
        case THEATER_ROW_LOAD:
            menu_play_sfx(4);
            mc_prepare_replay_load(menu_bgm_poll, replay_theater_bg_draw);
            menu_stack_push((struct GTScreenDescriptor *)g_gtos_memcard_screen_desc);
            result = 3;
            break;
        case THEATER_ROW_RENAME:
            menu_play_sfx(4);
            mc_prepare_replay_save(0, 2, 0, 0, 0, 0, 0, 0, menu_bgm_poll, replay_theater_bg_draw);
            menu_stack_push((struct GTScreenDescriptor *)g_gtos_memcard_screen_desc);
            result = 3;
            break;
        case THEATER_ROW_DELETE:
            menu_play_sfx(4);
            mc_prepare_replay_save(0, 1, 0, 0, 0, 0, 0, 0, menu_bgm_poll, replay_theater_bg_draw);
            menu_stack_push((struct GTScreenDescriptor *)g_gtos_memcard_screen_desc);
            result = 3;
            break;
        case THEATER_ROW_DEMO:
            menu_play_sfx(4);
            mc_prepare_replay_load(menu_bgm_poll, replay_theater_bg_draw);
            menu_stack_push(&g_gtmain_demo_replay_menu_screen);
            result = 3;
            break;
        default:
            menu_play_sfx(4);
            menu_stack_push(&g_gtmain_menu_exit_screen_desc);
            result = 3;
            break;
        case SCROLL_MENU_NONE:
            break;
        }
    }
    return result;
}

extern unsigned char *k_gtmain_replay_theater_desc_table[5];
void scroll_menu_draw(int, void *, int, int, int, int, int, void *);

#if defined(VERSION_US)
void font_set_mode(int);
void font_set_face(int);
int menu_gray_color(int);
void font_set_tint(unsigned int);
#elif defined(VERSION_EU)
void font_set_mode(int);
void font_set_face(int);
int menu_gray_color(int);
void font_set_tint(unsigned int);
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
void draw_kanji_string(int ot, int x, int y, unsigned char *str);
int kanji_string_width(int text);
#else
void draw_kanji_string(int ot, int x, int y, unsigned char *str);
int kanji_string_width(int str);
#endif

static int replay_theater_draw(int ot, int x, int y, int fb_y, int shade)
{
    unsigned char *str;
    int panel_offset, label_offset;

    panel_offset = (scroll_menu_height(&g_gtmain_replay_theater_scroll_menu) >> 1) - 120;
    scroll_menu_draw((int)ot, &g_gtmain_replay_theater_scroll_menu, x + 76,
                  y - panel_offset,
                  fb_y, shade, 0, 0);
    str = k_gtmain_replay_theater_desc_table[g_gtmain_replay_theater_scroll_menu.selected];
#ifdef VERSION_WEST
    font_set_mode(0);
    font_set_face(RACE_FONT_12);
    shade >>= 1;
    font_set_tint(menu_gray_color(shade));
    label_offset = (kanji_string_width((int)str) >> 1) - 160;
    draw_kanji_string(ot, x - label_offset, y + 208, (int)str);
    draw_replay_picture(ot + 8000, x, y, shade, shade, shade);
#else
    label_offset = (kanji_string_width((int)str) >> 1) - 160;
    draw_kanji_string(ot, x - label_offset, y + 208, str);
    draw_replay_picture(ot + 8000, x, y, shade >> 1, shade >> 1, shade >> 1);
#endif
    return 0;
}

static int replay_theater_init(void)
{
    scroll_menu_reset_gtmain(&g_gtmain_replay_theater_scroll_menu);
#if defined(VERSION_US) || defined(VERSION_EU)
    menu_bgm_play(6);
#else
    menu_bgm_play(5);
#endif
    return 0;
}

/* The arcade front end shares these tile descriptors between its menus. */
struct ArcadeTile {
    unsigned int clut, texture, size, draw_size;
};
#if defined(VERSION_US) || defined(VERSION_EU)
struct ArcadeTile arcade_tiles[28] = {
    { 31, 0x7c3e1888, 0x00180078, 0x00180078 },
    { 31, 0x7c3f3000, 0x001800a0, 0x001800a0 },
    { 31, 0x7c7c4800, 0x00180070, 0x00180070 },
    { 31, 0x7c7d6000, 0x001800a0, 0x001800a0 },
    { 31, 0x7c7e7800, 0x001800e8, 0x001800e8 },
    { 31, 0x7c7f9000, 0x001800d8, 0x001800d8 },
    { 31, 0x7c3d1800, 0x00180088, 0x00180088 },
    { 31, 0x7c3c0000, 0x001800a8, 0x001800a8 },
    { 31, 0x7cbc4870, 0x00180090, 0x00180090 },
    { 31, 0x7cbe30a0, 0x00180060, 0x00180060 },
    { 31, 0x7cbda800, 0x00180098, 0x00180098 },
    { 31, 0x7cbfc000, 0x001800a0, 0x001800a0 },
    { 31, 0x7cfcd800, 0x00180078, 0x00180078 },
    { 31, 0x7e3d60f0, 0x00100010, 0x00100010 },
    { 31, 0x7e3e70f0, 0x00100010, 0x00100010 },
    { 31, 0x7e3f80e8, 0x00100010, 0x00100010 },
    { 31, 0x7e7cd0a0, 0x00100010, 0x00100010 },
    { 31, 0x7e7dd0b0, 0x00100010, 0x00100010 },
    { 31, 0x7e7ed0c0, 0x00100010, 0x00100010 },
    { 31, 0x7e7fd0d0, 0x00100010, 0x00100010 },
    { 31, 0x7ebcd0e0, 0x00100010, 0x00100010 },
    { 31, 0x7dbe00a8, 0x00100058, 0x00100058 },
    { 31, 0x7dbf60a0, 0x00180028, 0x00180028 },
    { 31, 0x7dfc60c8, 0x00180028, 0x00180028 },
    { 31, 0x7dfda898, 0x00100030, 0x00100030 },
    { 31, 0x7dfeb0c8, 0x00100030, 0x00100030 },
    { 31, 0x7dffc0a0, 0x00100030, 0x00100030 },
    { 31, 0x7e3cc0d0, 0x00100030, 0x00100030 },
};
#else
struct ArcadeTile arcade_tiles[28] = {
    { 31, 0x7c3c0000, 0x001800a8, 0x001800a8 },
    { 31, 0x7c3d1800, 0x00180088, 0x00180088 },
    { 31, 0x7c3e1888, 0x00180078, 0x00180078 },
    { 31, 0x7c3f3000, 0x001800a0, 0x001800a0 },
    { 31, 0x7c7c4800, 0x00180070, 0x00180070 },
    { 31, 0x7c7d6000, 0x001800a0, 0x001800a0 },
    { 31, 0x7c7e7800, 0x001800e8, 0x001800e8 },
    { 31, 0x7c7f9000, 0x001800d8, 0x001800d8 },
    { 31, 0x7cbc4870, 0x00180090, 0x00180090 },
    { 31, 0x7cbd30a0, 0x0018005c, 0x0018005c },
    { 31, 0x7cbe60a0, 0x00180060, 0x00180060 },
    { 31, 0x7cbfa800, 0x00180060, 0x00180060 },
    { 31, 0x7cfca860, 0x00180090, 0x00180090 },
    { 31, 0x7cfd00a8, 0x00100010, 0x00100010 },
    { 31, 0x7cfe00b8, 0x00100010, 0x00100010 },
    { 31, 0x7cff00c8, 0x00100010, 0x00100010 },
    { 31, 0x7d3c00d8, 0x00100010, 0x00100010 },
    { 31, 0x7d3d00e8, 0x00100010, 0x00100010 },
    { 31, 0x7d3e78e8, 0x00100010, 0x00100010 },
    { 31, 0x7d3f88e8, 0x00100010, 0x00100010 },
    { 31, 0x7d7c90d8, 0x00100010, 0x00100010 },
    { 31, 0x7d7dc000, 0x00100058, 0x00100058 },
    { 31, 0x7d7ec058, 0x00180028, 0x00180028 },
    { 31, 0x7d7fc080, 0x00180028, 0x00180028 },
    { 31, 0x7dbcc0a8, 0x00100030, 0x00100030 },
    { 31, 0x7dbdd000, 0x00100030, 0x00100030 },
    { 31, 0x7dbed0a8, 0x00100030, 0x00100030 },
    { 31, 0x7dbfd830, 0x00100030, 0x00100030 },
};
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
unsigned char arcade_machine_group_sizes[12] = { 4, 4, 4, 4, 2, 4, 4, 4, 3, 3 };
#else
unsigned char arcade_machine_group_sizes[12] = { 4, 4, 4, 4, 4, 4, 2, 3, 3, 3 };
#endif
struct ArcadeMachine {
    unsigned char group;
    unsigned char flags;
    unsigned char color[4];
    unsigned short index;
    unsigned short value;
};
#if defined(VERSION_US) || defined(VERSION_EU)
struct ArcadeMachine arcade_machines[40] = {
    {  0, 0x30, { 205, 255, 255, 0 }, 15, 280 },
    {  0, 0x10, { 205, 205, 155, 0 }, 14, 280 },
    {  0, 0x50, { 155, 155, 155, 0 }, 12, 205 },
    {  0, 0x80, { 105,  55, 155, 0 }, 13, 150 },
    {  1, 0x20, { 205, 255, 255, 0 },  6, 280 },
    {  1, 0x40, { 155, 155, 155, 0 },  7, 200 },
    {  1, 0x40, { 155, 105, 255, 0 },  5, 200 },
    {  1, 0x80, { 105, 105, 155, 0 },  4, 170 },
    {  2, 0x12, { 205, 255, 255, 0 },  0, 265 },
    {  2, 0x50, { 105, 155, 205, 0 },  1, 215 },
    {  2, 0x90, {  55,  55, 205, 0 },  2, 130 },
    {  2, 0x90, { 105, 105, 205, 0 },  3, 130 },
    {  3, 0x32, { 205, 255, 205, 0 },  9, 280 },
    {  3, 0x40, { 155, 255, 255, 0 }, 10, 230 },
    {  3, 0x40, { 155, 155, 255, 0 },  8, 200 },
    {  3, 0x80, { 105, 105, 205, 0 }, 11, 175 },
    {  4, 0x10, { 205, 255, 105, 0 }, 24, 340 },
    {  4, 0x10, { 205, 255, 105, 0 }, 25, 340 },
    {  4, 0x10, { 255, 255, 255, 0 }, 24, 280 },
    {  4, 0x10, { 255, 255, 255, 0 }, 24, 280 },
    {  5, 0x10, { 205, 205, 105, 0 }, 31, 289 },
    {  5, 0x10, { 255, 255, 155, 0 }, 30, 335 },
    {  5, 0x10, { 255, 255, 155, 0 }, 29, 335 },
    {  5, 0x10, { 255, 255,  55, 0 }, 32, 441 },
    {  6, 0x12, { 205, 205, 255, 0 }, 22, 280 },
    {  6, 0x30, { 155, 205, 205, 0 }, 20, 255 },
    {  6, 0x20, { 205, 205, 255, 0 }, 21, 245 },
    {  6, 0x50, { 105, 155, 155, 0 }, 23, 240 },
    {  7, 0x32, { 155, 255, 255, 0 }, 18, 280 },
    {  7, 0x32, { 155, 155, 205, 0 }, 16, 280 },
    {  7, 0x32, { 155, 255, 255, 0 }, 19, 280 },
    {  7, 0x32, { 155, 155, 255, 0 }, 17, 280 },
    { 10, 0x10, { 255, 255, 205, 0 }, 28, 223 },
    { 10, 0x10, { 255, 255, 205, 0 }, 27, 456 },
    { 10, 0x10, { 255, 255, 205, 0 }, 26, 400 },
    { 10, 0x10, { 255, 255, 255, 0 }, 27, 455 },
    {  9, 0x10, { 255, 255, 155, 0 }, 33, 355 },
    {  9, 0x10, { 255, 255, 205, 0 }, 34, 345 },
    {  9, 0x10, { 255, 255, 205, 0 }, 35, 340 },
    {  9, 0x10, { 255, 255, 255, 0 }, 35, 280 },
};
#else
struct ArcadeMachine arcade_machines[40] = {
    {  0, 0x32, { 155, 255, 255, 0 }, 18, 280 },
    {  0, 0x32, { 155, 155, 205, 0 }, 16, 280 },
    {  0, 0x32, { 155, 255, 255, 0 }, 19, 280 },
    {  0, 0x32, { 155, 155, 255, 0 }, 17, 280 },
    {  1, 0x12, { 205, 205, 255, 0 }, 22, 280 },
    {  1, 0x30, { 155, 205, 205, 0 }, 20, 255 },
    {  1, 0x20, { 205, 205, 255, 0 }, 21, 245 },
    {  1, 0x90, { 105,  55, 155, 0 }, 23, 130 },
    {  2, 0x30, { 205, 255, 255, 0 }, 15, 280 },
    {  2, 0x50, { 155, 155, 155, 0 }, 14, 205 },
    {  2, 0x50, { 155, 155, 155, 0 }, 12, 205 },
    {  2, 0x80, { 105,  55, 155, 0 }, 13, 150 },
    {  3, 0x20, { 205, 255, 255, 0 },  6, 280 },
    {  3, 0x40, { 155, 155, 155, 0 },  7, 200 },
    {  3, 0x40, { 155, 105, 255, 0 },  5, 200 },
    {  3, 0x80, { 105, 105, 155, 0 },  4, 170 },
    {  4, 0x12, { 205, 255, 255, 0 },  0, 265 },
    {  4, 0x50, { 105, 155, 205, 0 },  1, 215 },
    {  4, 0x90, {  55,  55, 205, 0 },  3, 130 },
    {  4, 0x80, { 105, 105, 255, 0 },  2, 170 },
    {  5, 0x32, { 205, 255, 205, 0 },  9, 280 },
    {  5, 0x30, { 155, 255, 255, 0 }, 10, 280 },
    {  5, 0x40, { 155, 155, 255, 0 },  8, 200 },
    {  5, 0x80, { 105, 105, 205, 0 }, 11, 175 },
    {  6, 0x10, { 205, 255, 105, 0 }, 24, 340 },
    {  6, 0x10, { 205, 255, 105, 0 }, 25, 340 },
    {  6, 0x10, { 255, 255, 255, 0 }, 24, 280 },
    {  6, 0x10, { 255, 255, 255, 0 }, 24, 280 },
    {  7, 0x10, { 205, 205, 105, 0 }, 31, 289 },
    {  7, 0x10, { 255, 255, 155, 0 }, 30, 335 },
    {  7, 0x10, { 255, 255, 155, 0 }, 29, 335 },
    {  7, 0x10, { 255, 255, 255, 0 }, 29, 280 },
    {  9, 0x10, { 255, 255, 205, 0 }, 28, 223 },
    {  9, 0x10, { 255, 255, 205, 0 }, 27, 456 },
    {  9, 0x10, { 255, 255, 205, 0 }, 26, 400 },
    {  9, 0x10, { 255, 255, 255, 0 }, 27, 455 },
    { 11, 0x10, { 255, 255, 155, 0 }, 32, 355 },
    { 11, 0x10, { 255, 255, 205, 0 }, 33, 345 },
    { 11, 0x10, { 255, 255, 205, 0 }, 34, 340 },
    { 11, 0x10, { 255, 255, 255, 0 }, 34, 280 },
};
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
extern char arcade_race_type_text[], arcade_course_text[], arcade_machine_cards[];
extern char arcade_distance_text[];
extern char arcade_bonus_caption[];
#else
extern char k_gtmain_str_single_race[], k_gtmain_str_time_attack[], k_gtmain_str_2p_versus[];
#endif
extern char k_gtmain_mc_save_game_label[], k_gtmain_mc_load_game_label[];
struct ScrollMenuItem arcade_main_items[6] = {
#if defined(VERSION_US) || defined(VERSION_EU)
    { 0, 0, arcade_race_type_text }, { 0, 0, arcade_race_type_text + 17 },
    { 0, 0, arcade_race_type_text + 34 }, { 0, 0, arcade_bonus_caption },
    { 0, 0, k_gtmain_mc_load_game_label }, { 0, 0, k_gtmain_mc_save_game_label },
#else
    { 0, 0, k_gtmain_str_single_race }, { 0, 0, k_gtmain_str_time_attack }, { 0, 0, k_gtmain_str_2p_versus },
    { 0, 0, k_gtmain_arcade_str_goodies }, { 0, 0, k_gtmain_mc_load_game_label }, { 0, 0, k_gtmain_mc_save_game_label },
#endif
};
static struct ScrollMenu arcade_main_menu = { 6, 0, 6, 4, arcade_main_items, 0, 22, 4, 1, 0 };
struct ScrollMenuItem arcade_maker_items[10] = {
    { 2, 0, &arcade_tiles[0] }, { 2, 0, &arcade_tiles[1] }, { 2, 0, &arcade_tiles[2] },
    { 2, 0, &arcade_tiles[3] }, { 2, 0, &arcade_tiles[4] }, { 2, 0, &arcade_tiles[5] },
    { 2, 0, &arcade_tiles[6] }, { 2, 0, &arcade_tiles[7] },
#if defined(VERSION_US) || defined(VERSION_EU)
    { 2, 0, &arcade_tiles[10] }, { 2, 0, &arcade_tiles[9] },
#else
    { 2, 0, &arcade_tiles[8] }, { 2, 0, &arcade_tiles[11] },
#endif
};
static struct ScrollMenu arcade_maker_menu = { 10, 0, 6, 127, arcade_maker_items, 0, 22, 2, 0, 0 };
extern char g_gtmain_jp_arcade_card_0[], g_gtmain_jp_arcade_card_1[], g_gtmain_jp_arcade_card_2[];
struct ScrollMenuItem arcade_machine_items[3] = {
#if defined(VERSION_US) || defined(VERSION_EU)
    { 2, 0, arcade_machine_cards }, { 2, 0, arcade_machine_cards + 16 },
    { 2, 0, arcade_machine_cards + 32 },
#else
    { 2, 0, g_gtmain_jp_arcade_card_0 }, { 2, 0, g_gtmain_jp_arcade_card_1 }, { 2, 0, g_gtmain_jp_arcade_card_2 },
#endif
};
static struct ScrollMenu arcade_machine_menu = { 3, 0, 3, 8, arcade_machine_items, 0, 25, 8, 0, 0 };
static unsigned char arcade_course_order[8] = { 0, 1, 2, 3, 4, 5, 6, 7 };
extern const char grand_valley_distance[8];
extern const char special_route5_distance[8];
extern const char deep_forest_distance[8];
extern const char autumn_ring_distance[8];
extern const char clubman_route5_distance[8];
extern const char grand_valley_east_distance[8];
extern const char trial_mountain_distance[8];
extern const char high_speed_ring_distance[8];
extern const char special_route11_distance[8];
const char *arcade_course_distance[8] = {
#if defined(VERSION_US) || defined(VERSION_EU)
    arcade_distance_text, arcade_distance_text + 9, arcade_distance_text + 18,
    arcade_distance_text + 27, arcade_distance_text + 36, arcade_distance_text + 45,
    arcade_distance_text + 54, arcade_distance_text + 63,
#else
    high_speed_ring_distance, trial_mountain_distance, grand_valley_east_distance, clubman_route5_distance, autumn_ring_distance, deep_forest_distance, special_route5_distance, grand_valley_distance,
#endif
};
struct ArcadeCourseItem {
    unsigned int flags;
    struct ArcadeTile *tile;
    char *name;
};
struct ArcadeCourseItem arcade_course_items[8] = {
#if defined(VERSION_US) || defined(VERSION_EU)
    { 2, &arcade_tiles[13], arcade_course_text + 0xae }, { 2, &arcade_tiles[14], arcade_course_text + 0xca },
    { 2, &arcade_tiles[15], arcade_course_text + 0x0d }, { 2, &arcade_tiles[16], arcade_course_text + 0x76 },
    { 2, &arcade_tiles[17], arcade_course_text + 0x3d }, { 2, &arcade_tiles[18], arcade_course_text + 0xbe },
    { 2, &arcade_tiles[19], arcade_course_text + 0x60 }, { 2, &arcade_tiles[20], arcade_course_text },
#else
    { 2, &arcade_tiles[13], k_gtmain_course_str_high_speed_ring }, { 2, &arcade_tiles[14], k_gtmain_course_str_trial_mountain },
    { 2, &arcade_tiles[15], k_gtmain_course_str_grand_valley_east_long }, { 2, &arcade_tiles[16], k_gtmain_course_str_csr5_long },
    { 2, &arcade_tiles[17], k_gtmain_course_str_autumn_ring }, { 2, &arcade_tiles[18], k_gtmain_course_str_deep_forest },
    { 2, &arcade_tiles[19], k_gtmain_course_str_ssr5_long }, { 2, &arcade_tiles[20], k_gtmain_course_str_grand_valley },
#endif
};
struct ArcadeCourseMenu {
    unsigned char count, cursor, first, wrap;
    unsigned int line_height;
    struct ArcadeCourseItem *items;
    unsigned int state;
};
static struct ArcadeCourseMenu arcade_course_menu = { 8, 0, 0, 1, 16, arcade_course_items, 0 };
static unsigned char arcade_course_order_hifi[4] = { 3, 6, 8 };
const char *arcade_course_distance_hifi[3] = {
#if defined(VERSION_US) || defined(VERSION_EU)
    arcade_distance_text + 72, arcade_distance_text + 81, arcade_distance_text + 90,
#else
    clubman_route5_distance, special_route5_distance, special_route11_distance,
#endif
};
struct ArcadeCourseItem arcade_course_items_hifi[3] = {
#if defined(VERSION_US) || defined(VERSION_EU)
    { 2, &arcade_tiles[13], arcade_course_text + 0x76 }, { 2, &arcade_tiles[14], arcade_course_text + 0x60 },
    { 2, &arcade_tiles[15], arcade_course_text + 0x49 },
#else
    { 2, &arcade_tiles[13], k_gtmain_course_str_csr5_long }, { 2, &arcade_tiles[14], k_gtmain_course_str_ssr5_long }, { 2, &arcade_tiles[15], k_gtmain_course_str_ssr11 },
#endif
};
static struct ArcadeCourseMenu arcade_course_menu_hifi = { 3, 0, 0, 1, 16, arcade_course_items_hifi, 0 };
struct ScrollMenuItem arcade_maker_panel_items[10] = {
    { 3, 96, &arcade_tiles[0] }, { 3, 96, &arcade_tiles[1] }, { 3, 96, &arcade_tiles[2] },
    { 3, 96, &arcade_tiles[3] }, { 3, 96, &arcade_tiles[4] }, { 3, 96, &arcade_tiles[5] },
    { 3, 96, &arcade_tiles[6] }, { 3, 96, &arcade_tiles[7] },
#if defined(VERSION_US) || defined(VERSION_EU)
    { 3, 96, &arcade_tiles[10] }, { 3, 96, &arcade_tiles[9] },
#else
    { 3, 96, &arcade_tiles[8] }, { 3, 96, &arcade_tiles[11] },
#endif
};
static struct ScrollMenu arcade_maker_panels[2] = {
    { 10, 0, 3, 127, arcade_maker_panel_items, 0, 18, 1, 0, 0 },
    { 10, 0, 3, 127, arcade_maker_panel_items, 0, 18, 1, 0, 0 },
};

static struct MenuScreen g_gtmain_demo_replay_menu_screen = {
    0x200, (char *)g_rpl_title, demo_replay_input, demo_replay_draw, demo_replay_init, demo_replay_init, 0x13,
};


void draw_replay_picture(int ot, int x, int y, int r, int g, int b)
{
    int rgb = (r & 0xff) | ((g & 0xff) << 8) | ((b & 0xff) << 16) | 0x01000000;
    add_sprite_prim(ot, (x & 0xffff) | (y << 16), 0x3ff00000, 0x00f00100, rgb);
    add_tpage_prim(ot, 684);
    add_sprite_prim(ot, ((x + 256) & 0xffff) | (y << 16), 0x3ff00000, 0x00f00040, rgb);
    add_tpage_prim(ot, 686);
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
const unsigned int zero_word = 0; /* 4 bytes; nothing reads it */
const char grand_valley_distance[8] = "4.960km";
const char special_route5_distance[8] = "3.776km";
const char deep_forest_distance[8] = "3.580km";
const char autumn_ring_distance[8] = "2.950km";
const char clubman_route5_distance[8] = "2.466km";
const char grand_valley_east_distance[8] = "3.025km";
const char trial_mountain_distance[8] = "3.979km";
const char high_speed_ring_distance[8] = "3.100km";
const char special_route11_distance[8] = "4.894km";
#endif
