#include "gt_config.h"
#include "menu_sfx.h"
#if GT_LOCALE_WEST
#if GT_LOCALE_EU
#define SL_MENU               g_gtmain_mc_setting_list_menu
#define SL_NEW_SLOT_IDX       g_gtos_setting_new_slot_idx_eu
#define SL_DATA_PTR           g_gtos_setting_data_ptr_eu
#define SL_ENTRIES            g_gtos_setting_list_entries_eu
#define SL_COMPAT_FLAGS       g_gtos_setting_compat_flags_eu
#define SL_OPS                g_gtos_setting_list_ops_eu
#define SL_DELETE_MODE        g_gtos_setting_delete_mode_eu
#define SL_PENDING_FLAG       g_gtos_setting_pending_flag_eu
#define SL_LOAD_BUILD         setting_load_list_build_eu
#define SL_LOAD_INPUT         setting_load_list_input
#define SL_DRAW               setting_load_list_draw
#define SL_SAVE_BUILD         setting_save_list_build
#define SL_SAVE_INPUT         setting_save_list_input
#else
#define SL_MENU               g_gtmain_mc_setting_list_menu
#define SL_NEW_SLOT_IDX       g_gtos_setting_new_slot_idx_us
#define SL_DATA_PTR           g_gtos_setting_data_ptr_us
#define SL_ENTRIES            g_gtos_setting_list_entries_us
#define SL_COMPAT_FLAGS       g_gtos_setting_compat_flags_us
#define SL_OPS                g_gtos_setting_list_ops_us
#define SL_DELETE_MODE        g_gtos_setting_delete_mode_us
#define SL_PENDING_FLAG       g_gtos_setting_pending_flag_us
#define SL_LOAD_BUILD         setting_load_list_build_us
#define SL_LOAD_INPUT         setting_load_list_input
#define SL_DRAW               setting_load_list_draw
#define SL_SAVE_BUILD         setting_save_list_build
#define SL_SAVE_INPUT         setting_save_list_input
#endif
/* Shared Western (US/EU) setting list builder, input, and drawer included by
 * setting_list_us.c and setting_list_eu.c with regional symbol macros. */
#include <sys/types.h>
#include <stdio.h>
#include "card_lists.h"
#include "scroll_menu.h"
#include "menu_input.h"

struct ScrollMenu SL_MENU = { 0, 0, 0, 4, 0, 0, 26, 4, 1, 0, 0, 0 };
extern unsigned short SL_NEW_SLOT_IDX;
extern struct SettingEntry *SL_DATA_PTR;
extern struct ScrollMenuItem *SL_ENTRIES;
extern signed char *SL_COMPAT_FLAGS;
extern char SL_OPS[3];
extern char SL_DELETE_MODE;
extern signed char SL_PENDING_FLAG;

int menu_gray_color(int);
void scroll_menu_reset_gtos(struct ScrollMenu *menu);
void scroll_menu_set_selected(struct ScrollMenu *menu, int selected);
int scroll_menu_sync_previous_gtos(struct ScrollMenu *menu);
int scroll_menu_input(struct ScrollMenu *menu, unsigned short *pad);
void scroll_menu_draw(int ot, struct ScrollMenu *m, int x, int y, int state, int bright, int record_layout, ScrollMenuLayout *layout);
void mc_setting_delete(struct SettingData *, int);
void setting_list_draw_status(int, int, int, int);
void setting_list_draw_row(int, int, int, int, int, int, int, int);
int check_car_parts(unsigned short *target);
void font_set_face(int);
void font_set_mode(int);
void font_set_tint(unsigned int);
int SL_SAVE_BUILD(struct SettingListBuffer *buffer);

void SL_LOAD_BUILD(char *buf)
{
    struct SettingEntry *cars;
    struct ScrollMenuItem *entries;
    int count;
    int i;

    SL_DELETE_MODE = 0;
    SL_PENDING_FLAG = 0;
    SL_COMPAT_FLAGS = ((struct SettingListBuffer *)buf)->flags;
    cars = ((struct SettingListBuffer *)buf)->file.entries;
    SL_DATA_PTR = cars;
    entries = ((struct SettingListBuffer *)buf)->items;
    SL_ENTRIES = entries;

    printf("\nFILE ALL SIZE = 0x%x\n", 14436);
    printf("SETTING DATA TOP : 0x%x\n", cars);
    printf("LIST DATA TOP    : 0x%x (LIST1=%d, all=%d)\n", entries, 8, 120);
    printf("FLAG DATA TOP    : 0x%x\n\n", SL_COMPAT_FLAGS);

    count = 0;
    for (i = 0; i < 120; i++) {
        if (cars[i].used != 0) {
            int status;
            printf("LIST %d : car<%-3.3d> setting <%s> --------------\n", i, *(unsigned short *)cars[i].data, &cars[i]);
            entries[count].flags = 8;
            SL_ENTRIES[count].data = (void *)i;
            switch (check_car_parts((unsigned short *)cars[i].data)) {
            case 0:
                printf("\t<  oooo ENABLE DATA>\n");
                status = 0;
                break;
            case -1:
                printf("\t<  ---- other car data >\n");
                status = -1;
                break;
            default:
                printf("\t<  ---- need other parts. >\n");
                status = -2;
                break;
            }
            SL_COMPAT_FLAGS[count] = status;
            count++;
        }
    }

    entries[count].flags = 8;
    SL_ENTRIES[count].data = (void *)-2;
    SL_COMPAT_FLAGS[count] = 2;
    count++;

    SL_MENU.count = count;
    if (count >= 5) {
        SL_MENU.rows = 4;
    } else {
        SL_MENU.rows = count;
    }
    SL_MENU.items = entries;
    scroll_menu_reset_gtos(&SL_MENU);
}

int SL_LOAD_INPUT(struct MenuInput *input)
{
    int selected = -1;
    signed char *cursor = (signed char *)&SL_MENU + 1;
    unsigned int buttons = input->pressed | input->repeated;
    int current = *cursor;
    int result = -1;
    int kind;

    if (buttons & 0x100) {
        menu_play_sfx(MENU_SFX_CURSOR);
        scroll_menu_set_selected((struct ScrollMenu *)(cursor - 1), current - 10);
    } else if (buttons & 0x200) {
        menu_play_sfx(MENU_SFX_CURSOR);
        scroll_menu_set_selected((struct ScrollMenu *)(cursor - 1), current + 10);
    } else {
        selected = scroll_menu_input((struct ScrollMenu *)(cursor - 1), (unsigned short *)input);
    }
    if (selected == -2) {
        result = -2;
    } else {
        if (selected == -1)
            return result;
        kind = SL_COMPAT_FLAGS[selected];
        if (kind == 0) {
            result = (int)SL_ENTRIES[selected].data;
        } else if (kind == 2) {
            result = 120;
        } else {
            menu_play_sfx(MENU_SFX_ERROR);
        }
        printf("select %d\n", result);
    }
    return result;
}

void SL_DRAW(int ot, int x, int y, int state, int brightness)
{
    ScrollMenuLayout layout;
    int i;
    int index;
    signed char *item;

    scroll_menu_draw(ot, &SL_MENU, x + 160, y + 59, state, brightness, 1, &layout);
    font_set_mode(2);
    i = 0;
    item = layout.idx;
    for (;;) {
        int selected;
        index = *item;
        if (index < 0)
            break;
        if (index == SL_MENU.selected) {
            selected = 1;
            font_set_mode(2);
            font_set_face(2);
            font_set_tint(menu_gray_color(brightness >> 1));
            setting_list_draw_status(ot, x + 160, y + 192, SL_COMPAT_FLAGS[*item]);
        } else {
            selected = 0;
        }
        setting_list_draw_row(ot, layout.x[i], layout.y[i], layout.alpha[i],
                      (int)SL_ENTRIES[*item].data, SL_COMPAT_FLAGS[*item], selected, 0);
        i++;
        item++;
    }
}

int SL_SAVE_BUILD(struct SettingListBuffer *buffer)
{
    int freeSlot = -1;
    struct SettingEntry *setting;
    struct ScrollMenuItem *list;
    int count, slot, cursor;

    SL_OPS[1] = 0;
    SL_OPS[2] = 0;
    SL_COMPAT_FLAGS = ((struct SettingListBuffer *)buffer)->flags;
    setting = ((struct SettingListBuffer *)buffer)->file.entries;
    SL_DATA_PTR = setting;
    list = ((struct SettingListBuffer *)buffer)->items;
    SL_ENTRIES = list;
    printf("\nFILE ALL SIZE = %x\n", 0x3864);
    printf("SETTING DATA TOP : %x\n", setting);
    printf("LIST DATA TOP    : %x\n", list);
    printf("FLAG DATA TOP    : %x\n\n", SL_COMPAT_FLAGS);
    count = 0;
    for (slot = 0; slot < 120; ++slot) {
        if (setting[slot].used) {
            printf("%d : car<%-3.3d> setting <%s>.\n", slot, *(unsigned short *)setting[slot].data, setting[slot].name);
            list[count].flags = 8;
            SL_ENTRIES[count].data = (void *)slot;
            SL_COMPAT_FLAGS[count++] = 1;
        } else if (freeSlot < 0) {
            freeSlot = slot;
        }
    }
    SL_OPS[0] = 0;
    cursor = count;
    if (freeSlot >= 0) {
        SL_NEW_SLOT_IDX = cursor;
        printf("%d : new setting\n", freeSlot);
        list[cursor].flags = 8;
        SL_ENTRIES[cursor].data = (void *)freeSlot;
        SL_COMPAT_FLAGS[cursor] = 3;
        ++count;
        SL_OPS[0] = 1;
    } else {
        SL_NEW_SLOT_IDX = 0xffff;
    }
    list[count].flags = 8;
    SL_ENTRIES[count].data = (void *)-2;
    SL_COMPAT_FLAGS[count++] = 2;
    SL_MENU.count = count;
    if (count >= 5) {
        SL_MENU.rows = 4;
    } else {
        SL_MENU.rows = count;
    }
    SL_MENU.items = list;
    scroll_menu_reset_gtos((int)&SL_MENU);
    SL_MENU.selected = cursor;
    return scroll_menu_sync_previous_gtos((int)&SL_MENU);
}

int SL_SAVE_INPUT(char *buffer, unsigned short *pad)
{
    int item = -1;
    int result = -1;
    int buttons, cursor, flag;

    if (SL_OPS[2] > 0) {
        --SL_OPS[2];
        result = -3;
        if (SL_OPS[2] == 0) {
            printf("delete<%d>\n", SL_MENU.selected);
            mc_setting_delete((struct SettingData *)buffer, SL_MENU.selected);
            SL_SAVE_BUILD((struct SettingListBuffer *)buffer);
            SL_OPS[1] = 1;
        }
    } else {
        char *mode = &SL_DELETE_MODE;
        *mode = 0;
        SL_OPS[2] = 0;
        if ((pad[1] & 0xc00) == 0xc00) {
            *mode = 1;
        }
        buttons = pad[2] | pad[4];
        cursor = SL_MENU.selected;
        if (buttons & 0x100) {
            menu_play_sfx(MENU_SFX_CURSOR);
            scroll_menu_set_selected(&SL_MENU, cursor - 10);
        } else if (buttons & 0x200) {
            menu_play_sfx(MENU_SFX_CURSOR);
            scroll_menu_set_selected(&SL_MENU, cursor + 10);
        } else {
            item = scroll_menu_input(&SL_MENU, pad);
        }
        if (SL_OPS[1]) {
            if (item == -2) {
                result = -2;
            } else if (item == -1) {
                result = -3;
            } else {
                flag = SL_COMPAT_FLAGS[item];
                result = -3;
                if (flag == 2) {
                    result = 120;
                } else if (flag == 3) {
                    menu_play_sfx(MENU_SFX_ERROR);
                } else {
                    SL_OPS[2] = 16;
                    menu_play_sfx(MENU_SFX_SLIDE);
                }
            }
        } else {
            if (item == -2) {
                result = -2;
            } else if (item != -1) {
                if (SL_COMPAT_FLAGS[item] == 2) {
                    result = 120;
                } else {
                    result = (int)SL_ENTRIES[item].data;
                }
                printf("select %d\n", result);
            }
        }
    }
    return result;
}

#endif
