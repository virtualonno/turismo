#include "gt_config.h"
#include "../pause_menu.h"
#include "gt_crt.h"
#include "../gtmain_internal.h"
#include "screens/screens_decls.h"
#include "../gtmain_domain_decls.h"
#include "../gtmain_data_externs.h"


#if GT_LOCALE_WEST
unsigned char g_gtmain_default_pause_items[] = { 1, 3, 0 };
#if GT_LOCALE_EU
signed char g_gtmain_eu_pad1_unplug_frames = 0;
signed char g_gtmain_eu_pad2_unplug_frames = 0;
#else
signed char g_gtmain_us_pad1_unplug_frames = 0;
signed char g_gtmain_us_pad2_unplug_frames = 0;
#endif
#else
char *g_gtmain_default_pause_items[] = { k_gtmain_pause_continue_label, k_gtmain_pause_game_end_label, 0 };
#endif
char g_gtmain_pause_selected_idx = 0;
char g_gtmain_pause_item_count = 0;
char g_gtmain_pause_blink_frame = 0;
#if GT_LOCALE_WEST
void *g_gtmain_pause_active_list_ptr = g_gtmain_default_pause_items;
#if GT_LOCALE_EU
#define MODE3_TEXT (g_gtmain_str_pause_ghost - 0x10)
#else
#define MODE3_TEXT g_gtmain_str_pause_exit
#endif
char *g_gtmain_us_pause_label_table[8] = {
    0, g_gtmain_str_pause_continue, g_gtmain_str_pause_pit_in, MODE3_TEXT,
    g_gtmain_str_pause_start_qualify, g_gtmain_str_pause_start_finals, g_gtmain_str_pause_skip_qualify, g_gtmain_str_pause_ghost,
};

#if GT_LOCALE_US
#define PAUSE_PAD1_UNPLUG g_gtmain_us_pad1_unplug_frames
#define PAUSE_PAD2_UNPLUG g_gtmain_us_pad2_unplug_frames
#define PAUSE_REPLAY_FLAG g_gtmain_us_replay_flag
#define PAUSE_ACTIVE_FLAG g_gtmain_us_pause_active
#define PAUSE_EVENT_KIND  g_gtmain_us_active_event_kind
#else
#define PAUSE_PAD1_UNPLUG g_gtmain_eu_pad1_unplug_frames
#define PAUSE_PAD2_UNPLUG g_gtmain_eu_pad2_unplug_frames
#define PAUSE_REPLAY_FLAG g_gtmain_eu_replay_flag
#define PAUSE_ACTIVE_FLAG g_gtmain_eu_pause_active
#define PAUSE_EVENT_KIND  g_gtmain_eu_active_event_kind
#endif
int pad_connected(int);

int pause_check_pads(void)
{
    if (PAUSE_REPLAY_FLAG == 1) {
        PAUSE_PAD1_UNPLUG = 0;
        PAUSE_PAD2_UNPLUG = 0;
        return 1;
    }
    if (pad_connected(0) == 0) {
        if (++PAUSE_PAD1_UNPLUG >= 3) {
            PAUSE_PAD1_UNPLUG = 3;
            PAUSE_ACTIVE_FLAG = 1;
            return 0;
        }
    } else {
        PAUSE_PAD1_UNPLUG = 0;
    }
    if (*(unsigned char *)&PAUSE_EVENT_KIND == 2) {
        if (pad_connected(1) == 0) {
            if (++PAUSE_PAD2_UNPLUG >= 3) {
                PAUSE_PAD2_UNPLUG = 3;
                PAUSE_ACTIVE_FLAG = 1;
                return 0;
            }
        } else {
            PAUSE_PAD2_UNPLUG = 0;
        }
    }
    return 1;
}
#else
void *g_gtmain_pause_active_list_ptr = g_gtmain_default_pause_items;
#endif

void set_pause_menu_items(void *table)
{
    if (table == 0) {
        table = g_gtmain_default_pause_items;
    }
    g_gtmain_pause_active_list_ptr = table;
}

#if !GT_LOCALE_EU
void init_pause_menu(void)
{
    int max;
    int count;
    int len;

#if GT_LOCALE_WEST
    {
        int item;
        max = 0;
        g_gtmain_pause_active = 0;
        g_gtmain_us_pad1_unplug_frames = 0;
        g_gtmain_us_pad2_unplug_frames = 0;
        g_gtmain_pause_selected_idx = 0;
        count = 0;
        item = ((unsigned char *)g_gtmain_pause_active_list_ptr)[0];
        while (item != 0) {
            len = crt_strlen(g_gtmain_us_pause_label_table[item]);
            if (max < len) {
                max = len - 1;
            }
            count++;
            item = ((unsigned char *)g_gtmain_pause_active_list_ptr)[count];
        }
    }
#else
    {
        char *item = ((char **)g_gtmain_pause_active_list_ptr)[0];
        max = 0;
        g_gtmain_pause_active = 0;
        g_gtmain_pause_selected_idx = 0;
        count = 0;
        while (item != 0) {
            len = crt_strlen(item);
            if (max < len) {
                max = len - 1;
            }
            count++;
            item = ((char **)g_gtmain_pause_active_list_ptr)[count];
        }
    }
#endif
    g_gtmain_pause_menu_box.w = max * 9 + 4;
    g_gtmain_pause_menu_box.h = count * 10 + 4;
    g_gtmain_pause_menu_box.x = (320 - g_gtmain_pause_menu_box.w) >> 1;
    g_gtmain_pause_item_count = count;
    g_gtmain_pause_menu_box.y = (240 - g_gtmain_pause_menu_box.h) >> 1;
}
#endif
