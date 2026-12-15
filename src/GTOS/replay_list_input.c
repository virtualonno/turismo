#include "gt_config.h"
#include "menu_sfx.h"
#include <sys/types.h>
#include <stdio.h>
#include "gtos_internal.h"
#include "keyboard_state.h"
#include "replay_file.h"
#include "scroll_menu.h"

typedef struct {
    unsigned char item_flags;
    unsigned char kind;
    unsigned char pad_0[6];
} ReplayListEntry;

extern char g_gtos_replay_list_menu_cursor[];
struct ListItem;

#if GT_LOCALE_EU
extern char g_gtos_replay_list_cursor_eu[];
extern short g_gtos_replay_selected_slot_eu;
#elif GT_LOCALE_US
extern int g_gtos_replay_list_entries_us;
extern short g_gtos_replay_selected_slot_us;
#endif

void replay_dir_delete(ReplayFileHeader *file, int slot);
int scroll_menu_input(struct ScrollMenu *menu, unsigned short *pad);

enum {
    REPLAY_LIST_MODE_SAVE = 0,
    REPLAY_LIST_MODE_DELETE = 1
};

#if GT_LOCALE_EU
#define RPL_SAVE_ANIM         (*(unsigned char *)g_gtos_replay_delete_anim_eu)
#define RPL_SAVE_CURSOR       (g_gtos_replay_list_cursor_eu[0])
#define RPL_SAVE_DEL_MODE     (*(char *)&g_gtos_replay_delete_mode_eu)
#define RPL_SAVE_DEL_TINT     (*(char *)&g_gtos_replay_delete_tint_eu)
#define RPL_SAVE_DIM_INELIG   (*(char *)&g_gtos_replay_dim_ineligible_eu)
#define RPL_SAVE_DEL_CONFIRM  (*(char *)&g_gtos_replay_delete_confirm_eu)
#define RPL_SAVE_ENTRIES      ((ReplayListEntry *)g_gtos_replay_list_entries_eu)
#define RPL_SAVE_EDIT_SLOT    (g_gtos_replay_selected_slot_eu)
#else
#define RPL_SAVE_ANIM         (*(unsigned char *)g_gtos_replay_delete_anim)
#define RPL_SAVE_CURSOR       (g_gtos_replay_list_menu_cursor[0])
#define RPL_SAVE_DEL_MODE     g_gtos_replay_delete_chord
#define RPL_SAVE_DEL_TINT     (*(char *)&g_gtos_replay_delete_tint)
#define RPL_SAVE_DIM_INELIG   (*(char *)&g_gtos_replay_delete_filter)
#define RPL_SAVE_DEL_CONFIRM  (*(char *)&g_gtos_replay_normal_mode)
#define RPL_SAVE_ENTRIES      ((ReplayListEntry *)g_gtos_replay_list_items)
#define RPL_SAVE_EDIT_SLOT    (*(short *)&g_gtos_replay_edit_slot)
#endif

int mc_replay_save_input(unsigned short *input, int replay_buf, int replay_size)
{
    int result = -1;
    int slot;
    unsigned int type;
    int sound;

    if (RPL_SAVE_ANIM != 0) {
        result = -3;
        if (--RPL_SAVE_ANIM == 0) {
            printf("delete<%d>\n", RPL_SAVE_CURSOR);
            replay_dir_delete(replay_buf, RPL_SAVE_CURSOR);
            replay_list_build((char *)replay_buf, replay_size, REPLAY_LIST_MODE_SAVE, 0, 0, 0);
            RPL_SAVE_DEL_MODE = 1;
            RPL_SAVE_DEL_TINT = 1;
            RPL_SAVE_DIM_INELIG = 1;
            RPL_SAVE_DEL_CONFIRM = 0;
        }
    } else {
        if ((input[1] & REPLAY_DELETE_CHORD) == REPLAY_DELETE_CHORD) {
            RPL_SAVE_DEL_MODE = 1;
            RPL_SAVE_DEL_TINT = 1;
            RPL_SAVE_DIM_INELIG = 1;
            RPL_SAVE_DEL_CONFIRM = 0;
        } else {
            RPL_SAVE_DEL_MODE = 0;
            RPL_SAVE_DEL_TINT = 0;
            RPL_SAVE_DIM_INELIG = 0;
            RPL_SAVE_DEL_CONFIRM = 1;
        }
        slot = scroll_menu_input(g_gtos_replay_list_menu_state, input);
        switch (slot) {
        case -2:
            result = -2;
            break;
        case -1:
            if (RPL_SAVE_DEL_MODE)
                result = -3;
            break;
        default:
            type = RPL_SAVE_ENTRIES[slot].kind;
            if (RPL_SAVE_DEL_MODE) {
                if (type < 2) {
                    RPL_SAVE_ANIM = 16;
                    sound = MENU_SFX_SLIDE;
                } else if (type == 4) {
                    result = 64;
                    break;
                } else {
                    sound = MENU_SFX_ERROR;
                }
#if GT_LOCALE_EU
                result = -3;
                menu_play_sfx(sound);
#else
                menu_play_sfx(sound);
                result = -3;
#endif
            } else {
                if (type == 0) {
                    result = RPL_SAVE_CURSOR;
                    RPL_SAVE_EDIT_SLOT = result;
                } else if (type == 2) {
                    result = RPL_SAVE_CURSOR;
                    RPL_SAVE_EDIT_SLOT = -1;
                } else if (type == 4) {
                    result = 64;
                } else {
                    menu_play_sfx(MENU_SFX_ERROR);
                }
                printf("select %d\n", result);
            }
            break;
        }
    }
    return result;
}

void replay_list_clear_dirty(void)
{
    g_gtos_replay_list_dirty = 0;
}

int mc_replay_delete_input(int input, int replay_buf)
{
    unsigned char *timer;
    int count;
    int one;
    int result;
    int selected;
    unsigned char kind;
    ReplayListEntry *entries;

    timer = (unsigned char *)g_gtos_replay_delete_anim;
    count = *timer;
    one = 1;
    g_gtos_replay_delete_chord = one;
    *(char *)&g_gtos_replay_delete_tint = one;
    *(char *)&g_gtos_replay_delete_filter = one;
    *(char *)&g_gtos_replay_normal_mode = 0;
    result = -3;
    if (count != 0) {
        count--;
        *timer = count;
        if ((count & 0xff) == 0) {
            printf("delete<%d>\n", g_gtos_replay_list_menu_cursor[0]);
            replay_dir_delete(replay_buf, g_gtos_replay_list_menu_cursor[0]);
            replay_list_build(replay_buf, 0, REPLAY_LIST_MODE_DELETE, 0, 0, 0);
        }
    } else {
        selected = scroll_menu_input(g_gtos_replay_list_menu_state, input);
        if (selected == -2) {
            result = -2;
        } else if (selected != -1) {
            entries = (ReplayListEntry *)g_gtos_replay_list_items;
            kind = entries[selected].kind;
            if (kind < 2) {
                *timer = 0x10;
                g_gtos_replay_list_dirty = one;
                menu_play_sfx(MENU_SFX_SLIDE);
            } else if (kind == 5) {
                result = 0x41;
            } else {
                result = 0x40;
            }
            printf("select %d\n", result);
        }
    }
    return result;
}

#if GT_LOCALE_EU
#define RPL_LIST_DEL_MODE     (*(char *)&g_gtos_replay_delete_mode_eu)
#define RPL_LIST_DEL_TINT     (*(char *)&g_gtos_replay_delete_tint_eu)
#define RPL_LIST_DIM_INELIG   (*(char *)&g_gtos_replay_dim_ineligible_eu)
#define RPL_LIST_DEL_CONFIRM  (*(char *)&g_gtos_replay_delete_confirm_eu)
#define RPL_LIST_ENTRIES      ((ReplayListEntry *)g_gtos_replay_list_entries_eu)
#define RPL_LIST_EDIT_SLOT    (g_gtos_replay_selected_slot_eu)
#elif GT_LOCALE_US
#define RPL_LIST_DEL_MODE     (*(char *)&g_gtos_replay_delete_mode_us)
#define RPL_LIST_DEL_TINT     (*(char *)&g_gtos_replay_delete_tint_us)
#define RPL_LIST_DIM_INELIG   (*(char *)&g_gtos_replay_dim_ineligible_us)
#define RPL_LIST_DEL_CONFIRM  (*(char *)&g_gtos_replay_delete_confirm_us)
#define RPL_LIST_ENTRIES      ((ReplayListEntry *)g_gtos_replay_list_entries_us)
#define RPL_LIST_EDIT_SLOT    (g_gtos_replay_selected_slot_us)
#else
#define RPL_LIST_DEL_MODE     g_gtos_replay_delete_chord
#define RPL_LIST_DEL_TINT     (*(char *)&g_gtos_replay_delete_tint)
#define RPL_LIST_DIM_INELIG   (*(char *)&g_gtos_replay_delete_filter)
#define RPL_LIST_DEL_CONFIRM  (*(char *)&g_gtos_replay_normal_mode)
#define RPL_LIST_ENTRIES      ((ReplayListEntry *)g_gtos_replay_list_items)
#define RPL_LIST_EDIT_SLOT    (*(short *)&g_gtos_replay_edit_slot)
#endif

int mc_replay_rename_input(unsigned short *input, void *unused_buf)
{
    int selected;
    int result;
    unsigned char kind;
    ReplayListEntry *entries;

    RPL_LIST_DEL_MODE = 1;
    RPL_LIST_DEL_TINT = 1;
    RPL_LIST_DIM_INELIG = 1;
    RPL_LIST_DEL_CONFIRM = 0;
    result = -1;
    selected = scroll_menu_input(g_gtos_replay_list_menu_state, input);
    if (selected == -2) {
        result = -2;
    } else if (selected != result) {
        entries = RPL_LIST_ENTRIES;
        kind = entries[selected].kind;
        if (kind < 2) {
            RPL_LIST_EDIT_SLOT = selected;
            result = selected;
        } else if (kind == 5) {
            result = 0x41;
        } else {
            result = 0x40;
        }
        printf("select %d\n", result);
    }
    return result;
}

int replay_load_list_input(void *input, void *unused_dir)
{
    int selected;
    int result;

    RPL_LIST_DEL_MODE = 0;
    RPL_LIST_DEL_TINT = 0;
    RPL_LIST_DIM_INELIG = 1;
    RPL_LIST_DEL_CONFIRM = 0;
    result = -1;
    selected = scroll_menu_input(g_gtos_replay_list_menu_state, input);
    if (selected == -2) {
        result = -2;
    } else if (selected != -1) {
#if GT_LOCALE_WEST
        result = 0x40;
        if (RPL_LIST_ENTRIES[selected].kind < 2)
            result = selected;
#else
        if (RPL_LIST_ENTRIES[selected].kind < 2) {
            result = selected;
        } else {
            result = 0x40;
        }
#endif
        printf("select %d\n", result);
    }
    return result;
}

int mc_replay_load_input(unsigned short *input, void *unused_buf)
{
    int result;
    int selected;
    unsigned char kind;

    g_gtos_replay_delete_chord = 0;
    *(char *)&g_gtos_replay_delete_tint = 0;
    *(char *)&g_gtos_replay_delete_filter = 0;
    *(char *)&g_gtos_replay_normal_mode = 0;
    result = -1;
    selected = scroll_menu_input((int)g_gtos_replay_list_menu_state, input);
    if (selected == -2) {
        result = -2;
    } else if (selected != result) {
        kind = ((ReplayListEntry *)g_gtos_replay_list_items)[selected].kind;
        if (kind == 0) {
            result = selected;
        } else if (kind == 4) {
            result = 0x40;
        } else {
            menu_play_sfx(MENU_SFX_ERROR);
        }
        printf((int)"select %d\n", result);
    }
    return result;
}

#if GT_LOCALE_US
const char g_us_cup_empty[4] = "";
#elif GT_LOCALE_EU
const char g_eu_cup_empty[4] = "";
#endif

void replay_name_open(void)
{
    int idx;
    keyboard_state_init((KbState *)g_gtos_mc_osk_edit_state, 31, 256, g_gtos_replay_title_buf);
    idx = g_gtos_replay_edit_slot;
    if (idx >= 0) {
        kb_set_text((KbState *)g_gtos_mc_osk_edit_state, g_gtos_replay_header_ptr + (idx * 52 + 8));
    }
}
