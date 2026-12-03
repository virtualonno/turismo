#include "scroll_menu.h"
#include "menu_scroll.h"
/* Combined GTMAIN car-setting menu unit (mc_setting_load_list_build..mc_setting_save_list_build). */
#include <sys/types.h>
#include <stdio.h>
#include "setting.h"
#include "menu_input.h"
#include "gtmain_internal.h"

struct ScrollMenu g_gtmain_mc_setting_list_menu = { 0, 0, 0, 4, 0, 0, 26, 4, 1, 0, 0, 0 };
asm("\t.globl\tg_gtmain_mc_setting_list_cursor\ng_gtmain_mc_setting_list_cursor = g_gtmain_mc_setting_list_menu + 1\n"
#ifdef VERSION_US
    "\t.globl\tg_gtos_setting_list_menu_us\ng_gtos_setting_list_menu_us = g_gtmain_mc_setting_list_menu\n"
#elif defined(VERSION_EU)
    "\t.globl\tg_gtos_setting_list_menu_eu\ng_gtos_setting_list_menu_eu = g_gtmain_mc_setting_list_menu\n"
#else
    "\t.globl\tg_gtos_setting_list_menu_state\ng_gtos_setting_list_menu_state = g_gtmain_mc_setting_list_menu\n"
#endif
);

extern struct SettingEntry *g_gtmain_setting_file_entries_ptr;
extern int g_gtmain_setting_list_items_ptr;
extern int g_gtmain_setting_list_flags_ptr;
extern char g_gtmain_setting_list_flag_a;
extern signed char g_gtmain_setting_list_flag_b;
extern unsigned char g_gtmain_setting_has_free_slot;
extern unsigned short g_gtmain_setting_new_slot_index;


void mc_setting_load_list_build(int buf)
{
    struct SettingEntry *cars;
    struct ScrollMenuItem *entries;
    int count;
    int i;

    g_gtmain_setting_list_flag_a = 0;
    g_gtmain_setting_list_flag_b = 0;
    g_gtmain_setting_list_flags_ptr = buf + 17376;
    cars = (struct SettingEntry *)(buf + 512);
    g_gtmain_setting_file_entries_ptr = cars;
    entries = (struct ScrollMenuItem *)(buf + 16384);
    g_gtmain_setting_list_items_ptr = (int)entries;

    printf("\nFILE ALL SIZE = 0x%x\n", 14436);
    printf("SETTING DATA TOP : 0x%x\n", cars);
    printf("LIST DATA TOP    : 0x%x (LIST1=%d, all=%d)\n", entries, 8, 120);
    printf("FLAG DATA TOP    : 0x%x\n\n", g_gtmain_setting_list_flags_ptr);

    count = 0;
    for (i = 0; i < 120; i++) {
        if (cars[i].used != 0) {
            int status;
            printf("LIST %d : car<%-3.3d> setting <%s> --------------\n", i, *(unsigned short *)cars[i].data, &cars[i]);
            entries[count].flags = 8;
            ((struct ScrollMenuItem *)g_gtmain_setting_list_items_ptr)[count].data = (void *)i;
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
            ((signed char *)g_gtmain_setting_list_flags_ptr)[count] = status;
            count++;
        }
    }

    entries[count].flags = 8;
    ((struct ScrollMenuItem *)g_gtmain_setting_list_items_ptr)[count].data = (void *)-2;
    ((signed char *)g_gtmain_setting_list_flags_ptr)[count] = 2;
    count++;

    g_gtmain_mc_setting_list_menu.count = count;
    if (count >= 5) {
        g_gtmain_mc_setting_list_menu.rows = 4;
    } else {
        g_gtmain_mc_setting_list_menu.rows = count;
    }
    g_gtmain_mc_setting_list_menu.items = entries;
    scroll_menu_reset_gtmain(&g_gtmain_mc_setting_list_menu);
}

int mc_setting_load_list_input(struct MenuInput *input)
{
    int index = -1;
    unsigned int buttons = input->pressed | input->repeated;
    signed char *p = &g_gtmain_mc_setting_list_menu.selected;
    int current = *p;
    int result = -1;
    int kind;

    if (buttons & 0x100) {
        menu_play_sfx_gtmain(0);
        scroll_menu_set_selected_gtmain((int)(p - 1), current - 10);
    } else if (buttons & 0x200) {
        menu_play_sfx_gtmain(0);
        scroll_menu_set_selected_gtmain((int)(p - 1), current + 10);
    } else {
        index = scroll_menu_input((struct ScrollMenu *)(p - 1), (unsigned short *)(input));
    }
    if (index == -2) {
        result = -2;
    } else if (index != -1) {
        kind = ((char *)g_gtmain_setting_list_flags_ptr)[index];
        if (kind == 0) {
            result = (int)((struct ScrollMenuItem *)g_gtmain_setting_list_items_ptr)[index].data;
        } else if (kind == 2) {
            result = 120;
        } else {
            menu_play_sfx_gtmain(6);
        }
        printf("select %d\n", result);
    }
    return result;
}
#ifdef VERSION_US
asm("\t.globl\tsetting_load_list_input_us\nsetting_load_list_input_us = mc_setting_load_list_input\n");
#elif defined(VERSION_EU)
asm("\t.globl\tsetting_load_list_input_eu\nsetting_load_list_input_eu = mc_setting_load_list_input\n");
#else
asm("\t.globl\tsetting_load_list_input\nsetting_load_list_input = mc_setting_load_list_input\n");
#endif

int pack_gray_rgb(int);
void scroll_menu_draw(int ot, void *m, int x, int y, int state, int bright, int record_layout, int layout);
void setting_list_draw_status(int, int, int, int);
void setting_list_draw_row(int, int, int, int, int, int, int, int);
void bmp_font_select(int);
void font_set_code(int);
void bmp_font_set_color(int);

#ifdef VERSION_US
void mc_setting_list_draw_us(int ot, int x, int y, int state, int brightness)
{
    ScrollMenuLayout layout;
    int i;
    int index;
    signed char *item;

    scroll_menu_draw(ot, &g_gtmain_mc_setting_list_menu, x + 160, y + 59, state, brightness, 1, (int)&layout);
    font_set_code(2);
    i = 0;
    item = layout.idx;
    for (;;) {
        int selected;
        index = *item;
        if (index < 0)
            break;
        if (index == g_gtmain_mc_setting_list_menu.selected) {
            selected = 1;
            font_set_code(2);
            bmp_font_select(2);
            bmp_font_set_color(pack_gray_rgb(brightness >> 1));
            setting_list_draw_status(ot, x + 160, y + 192, ((signed char *)g_gtmain_setting_list_flags_ptr)[*item]);
        } else {
            selected = 0;
        }
        setting_list_draw_row(ot, layout.x[i], layout.y[i], layout.alpha[i],
                      (int)((struct ScrollMenuItem *)g_gtmain_setting_list_items_ptr)[*item].data, ((signed char *)g_gtmain_setting_list_flags_ptr)[*item], selected, 0);
        i++;
        item++;
    }
}
#elif defined(VERSION_EU)
void mc_setting_list_draw_eu(int ot, int x, int y, int state, int brightness)
{
    ScrollMenuLayout layout;
    int i;
    signed char *item;

    scroll_menu_draw(ot, &g_gtmain_mc_setting_list_menu, x + 160, y + 59, state, brightness, 1, (int)&layout);
    font_set_code(2);
    i = 0;
    item = layout.idx;
    for (;;) {
        int selected;
        if (*item < 0)
            break;
        if (*item == g_gtmain_mc_setting_list_menu.selected) {
            selected = 1;
            font_set_code(2);
            bmp_font_select(2);
            bmp_font_set_color(pack_gray_rgb(brightness >> 1));
            setting_list_draw_status(ot, x + 160, y + 192, ((signed char *)g_gtmain_setting_list_flags_ptr)[*item]);
        } else {
            selected = 0;
        }
        setting_list_draw_row(ot, layout.x[i], layout.y[i], layout.alpha[i],
                      (int)((struct ScrollMenuItem *)g_gtmain_setting_list_items_ptr)[*item].data, ((signed char *)g_gtmain_setting_list_flags_ptr)[*item], selected, 0);
        i++;
        item++;
    }
}
#else
void setting_load_list_draw(int ot, int x, int y, int state, int bright)
{
    ScrollMenuLayout layout;
    int row;
    signed char *idx;

    scroll_menu_draw(ot, &g_gtmain_mc_setting_list_menu, x + 160, y + 59, state, bright, 1, (int)&layout);
    font_set_code(2);
    row = 0;
    idx = layout.idx;
    for (;;) {
        int selected;
        if (*idx < 0)
            break;
        if (*idx == g_gtmain_mc_setting_list_menu.selected) {
            selected = 1;
            setting_list_draw_status(ot, x + 160, y + 192, ((signed char *)g_gtmain_setting_list_flags_ptr)[*idx]);
        } else {
            selected = 0;
        }
        setting_list_draw_row(ot, layout.x[row], layout.y[row], layout.alpha[row],
                      (int)((struct ScrollMenuItem *)g_gtmain_setting_list_items_ptr)[*idx].data, ((signed char *)g_gtmain_setting_list_flags_ptr)[*idx], selected, 0);
        row++;
        idx++;
    }
}
#endif

int mc_setting_save_list_build(char *buf)
{
    struct SettingEntry *cars;
    struct ScrollMenuItem *entries;
    int count;
    int i;
    int freeSlot = -1;
    int cursor;

    g_gtmain_setting_list_flag_a = 0;
    g_gtmain_setting_list_flag_b = 0;
    g_gtmain_setting_list_flags_ptr = (int)(buf + 17376);
    cars = (struct SettingEntry *)(buf + 512);
    g_gtmain_setting_file_entries_ptr = cars;
    entries = (struct ScrollMenuItem *)(buf + 16384);
    g_gtmain_setting_list_items_ptr = (int)entries;

    printf("\nFILE ALL SIZE = %x\n", 14436);
    printf("SETTING DATA TOP : %x\n", cars);
    printf("LIST DATA TOP    : %x\n", entries);
    printf("FLAG DATA TOP    : %x\n\n", g_gtmain_setting_list_flags_ptr);

    count = 0;
    for (i = 0; i < 120; i++) {
        if (cars[i].used != 0) {
            printf("%d : car<%-3.3d> setting <%s>.\n", i, *(unsigned short *)cars[i].data, &cars[i]);
            entries[count].flags = 8;
            ((struct ScrollMenuItem *)g_gtmain_setting_list_items_ptr)[count].data = (void *)i;
            ((signed char *)g_gtmain_setting_list_flags_ptr)[count] = 1;
            count++;
        } else if (freeSlot < 0) {
            freeSlot = i;
        }
    }

    g_gtmain_setting_has_free_slot = 0;
    cursor = count;
    if (freeSlot >= 0) {
        g_gtmain_setting_new_slot_index = count;
        printf("%d : new setting\n", freeSlot);
        entries[count].flags = 8;
        ((struct ScrollMenuItem *)g_gtmain_setting_list_items_ptr)[count].data = (void *)freeSlot;
        ((signed char *)g_gtmain_setting_list_flags_ptr)[count] = 3;
        count++;
        g_gtmain_setting_has_free_slot = 1;
    } else {
        g_gtmain_setting_new_slot_index = 0xffff;
    }

    entries[count].flags = 8;
    ((struct ScrollMenuItem *)g_gtmain_setting_list_items_ptr)[count].data = (void *)-2;
    ((signed char *)g_gtmain_setting_list_flags_ptr)[count] = 2;
    count++;
    g_gtmain_mc_setting_list_menu.count = count;
    if (count >= 5) {
        g_gtmain_mc_setting_list_menu.rows = 4;
    } else {
        g_gtmain_mc_setting_list_menu.rows = count;
    }
    g_gtmain_mc_setting_list_menu.items = entries;
    scroll_menu_reset_gtmain(&g_gtmain_mc_setting_list_menu);
    g_gtmain_mc_setting_list_menu.selected = cursor;
    return scroll_menu_sync_previous_gtmain(&g_gtmain_mc_setting_list_menu);
}

#ifdef VERSION_US
asm("\t.globl\tsetting_save_list_build_us\nsetting_save_list_build_us = mc_setting_save_list_build\n");
#elif defined(VERSION_EU)
asm("\t.globl\tsetting_save_list_build_eu\nsetting_save_list_build_eu = mc_setting_save_list_build\n");
#else
asm("\t.globl\tsetting_save_list_build\nsetting_save_list_build = mc_setting_save_list_build\n");
#endif

#ifdef VERSION_US
#define SETTING_LIST_ENTRIES g_gtos_setting_list_entries_us
#define SETTING_LIST_FLAGS g_gtos_setting_compat_flags_us
#define SETTING_LIST_UI_STATE g_gtos_setting_list_ops_us
#define SETTING_DELETE_MODE g_gtos_setting_delete_mode_us
#define SETTING_DELETE_SLOT setting_delete_slot_us
#elif defined(VERSION_EU)
#define SETTING_LIST_ENTRIES g_gtos_setting_list_entries_eu
#define SETTING_LIST_FLAGS g_gtos_setting_compat_flags_eu
#define SETTING_LIST_UI_STATE g_gtos_setting_list_ops_eu
#define SETTING_DELETE_MODE g_gtos_setting_delete_mode_eu
#define SETTING_DELETE_SLOT setting_delete_slot_eu
#else
#define SETTING_LIST_ENTRIES g_gtos_setting_menu_entries
#define SETTING_LIST_FLAGS g_gtos_setting_entry_flags
#define SETTING_LIST_UI_STATE g_gtos_setting_ui_flags
#define SETTING_DELETE_MODE g_gtos_setting_delete_mode
#define SETTING_DELETE_SLOT setting_delete_slot
#endif

extern struct ScrollMenuItem *SETTING_LIST_ENTRIES;
extern signed char *SETTING_LIST_FLAGS;
extern char SETTING_LIST_UI_STATE[3];
extern char SETTING_DELETE_MODE;
void menu_play_sfx(int);
void scroll_menu_set_selected(int, int);
int scroll_menu_poll(struct ScrollMenu *, unsigned short *);
void SETTING_DELETE_SLOT(struct SettingData *, int);

int setting_save_list_input(char *buffer, unsigned short *pad)
{
    int item = -1;
    int result = -1;
    int buttons, cursor, flag;

    if (SETTING_LIST_UI_STATE[2] > 0) {
        --SETTING_LIST_UI_STATE[2];
        result = -3;
        if (SETTING_LIST_UI_STATE[2] == 0) {
            printf("delete<%d>\n", g_gtmain_mc_setting_list_menu.selected);
            SETTING_DELETE_SLOT((struct SettingData *)buffer, g_gtmain_mc_setting_list_menu.selected);
            mc_setting_save_list_build(buffer);
            SETTING_LIST_UI_STATE[1] = 1;
        }
    } else {
        char *mode = &SETTING_DELETE_MODE;
        *mode = 0;
        SETTING_LIST_UI_STATE[2] = 0;
        if ((pad[1] & 0xc00) == 0xc00) {
            *mode = 1;
        }
        buttons = pad[2] | pad[4];
        cursor = g_gtmain_mc_setting_list_menu.selected;
        if (buttons & 0x100) {
            menu_play_sfx(0);
            scroll_menu_set_selected((int)&g_gtmain_mc_setting_list_menu, cursor - 10);
        } else if (buttons & 0x200) {
            menu_play_sfx(0);
            scroll_menu_set_selected((int)&g_gtmain_mc_setting_list_menu, cursor + 10);
        } else {
            item = scroll_menu_poll(&g_gtmain_mc_setting_list_menu, pad);
        }
        if (SETTING_LIST_UI_STATE[1]) {
            if (item == -2) {
                result = -2;
            } else if (item == -1) {
                result = -3;
            } else {
                flag = SETTING_LIST_FLAGS[item];
                result = -3;
                if (flag == 2) {
                    result = 120;
                } else if (flag == 3) {
                    menu_play_sfx(6);
                } else {
                    SETTING_LIST_UI_STATE[2] = 16;
                    menu_play_sfx(1);
                }
            }
        } else {
            if (item == -2) {
                result = -2;
            } else if (item != -1) {
                if (SETTING_LIST_FLAGS[item] == 2) {
                    result = 120;
                } else {
                    result = (int)SETTING_LIST_ENTRIES[item].data;
                }
                printf("select %d\n", result);
            }
        }
    }
    return result;
}
