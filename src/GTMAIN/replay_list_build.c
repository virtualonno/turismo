#include <stdio.h>
#include "replay_file.h"
#include "card_lists.h"
#include "gtmain_internal.h"
#include "replay_list_mode.h"

extern int g_gtmain_mc_replay_list_visible;
extern int g_gtmain_mc_replay_list_items_ptr;
extern short g_gtmain_replay_need_sectors;

struct ScrollMenu;
void scroll_menu_reset_gtmain(struct ScrollMenu *menu);

int mc_build_replay_list(char *buf, int size, int mode, int exec_mode, int course, int run_mode)
{
    int count = 0;
    int i = 0;
    int status = REPLAY_ROW_ENTRY_DISABLED;
    int free_sectors;
    int n;
    int selected;
    int visible;
    ReplayDir *directory;

    size = (size + 127) & ~127;
    g_gtmain_replay_list_delete_active = 0;
    *(signed char *)&g_gtmain_replay_list_delete_pulse = 0;
    *(signed char *)&g_gtmain_replay_list_dim_slots = 0;
    *(signed char *)&g_gtmain_replay_list_normal_select = 0;
    g_gtmain_replay_list_delete_timer[0] = 0;
    g_gtmain_mc_replay_buf_ptr = buf;
    g_gtmain_mc_replay_header_ptr = (char *)&((ReplayFileHeader *)buf)->dir;
    g_gtmain_replay_list_items_ptr = ((struct ReplayListBuffer *)buf)->items;
    g_gtmain_replay_need_sectors = size / 128;

    directory = &((ReplayFileHeader *)buf)->dir;
    free_sectors = directory->total_blocks - directory->used_blocks;
    n = directory->count;

    for (; i < n; i++) {
        int sectors;

        g_gtmain_replay_list_items_ptr[count].flags = 8;
        sectors = ((ReplayDir *)g_gtmain_mc_replay_header_ptr)->entries[i].blocks;
        switch (mode) {
        case REPLAY_LIST_GHOST:
            status = (((ReplayDir *)g_gtmain_mc_replay_header_ptr)->entries[i].exec_mode != exec_mode) |
                     (((ReplayDir *)g_gtmain_mc_replay_header_ptr)->entries[i].course != course) |
                     (((ReplayDir *)g_gtmain_mc_replay_header_ptr)->entries[i].run_mode != run_mode);
            printf(" %d : exec mode %d\n", i, ((ReplayDir *)g_gtmain_mc_replay_header_ptr)->entries[i].exec_mode);
            printf("      run mode %d\n", ((ReplayDir *)g_gtmain_mc_replay_header_ptr)->entries[i].run_mode);
            printf("      course %d\n", ((ReplayDir *)g_gtmain_mc_replay_header_ptr)->entries[i].course);
            break;
        case REPLAY_LIST_DELETE:
        case REPLAY_LIST_EDIT:
        case REPLAY_LIST_LOAD:
            status = REPLAY_ROW_ENTRY_OK;
            break;
        case REPLAY_LIST_SAVE:
            if (free_sectors + sectors < g_gtmain_replay_need_sectors) {
                status = REPLAY_ROW_ENTRY_DISABLED;
            } else {
                status = REPLAY_ROW_ENTRY_OK;
            }
            break;
        }
        g_gtmain_replay_list_items_ptr[count].param = status;
        count++;
    }

    selected = count - 1;
    switch (mode) {
    case REPLAY_LIST_SAVE:
        if (count < 64) {
            g_gtmain_replay_list_items_ptr[count].flags = 8;
            status = REPLAY_ROW_NEW_FILE_FULL;
            if (free_sectors >= g_gtmain_replay_need_sectors) {
                status = REPLAY_ROW_NEW_FILE;
            }
            g_gtmain_replay_list_items_ptr[count].param = status;
            count++;
            selected++;
        }
        break;
    case REPLAY_LIST_DELETE:
    case REPLAY_LIST_EDIT:
        if (*(signed char *)&g_gtmain_replay_title_edited_flag) {
            g_gtmain_replay_list_items_ptr[count].flags = 8;
            g_gtmain_replay_list_items_ptr[count].param = REPLAY_ROW_OK;
            count++;
        }
        selected = count;
        break;
    case REPLAY_LIST_LOAD:
    case REPLAY_LIST_GHOST:
    default:
        selected = 0;
        break;
    }

    g_gtmain_replay_list_items_ptr[count].flags = 8;
    g_gtmain_replay_list_items_ptr[count].param = REPLAY_ROW_EXIT;
    count++;
    g_gtmain_mc_replay_list_menu[0] = count;
    visible = count;
    if (visible >= 4) {
        visible = 3;
    }
    *(signed char *)&g_gtmain_mc_replay_list_visible = visible;
    g_gtmain_mc_replay_list_items_ptr = (int)g_gtmain_replay_list_items_ptr;
    scroll_menu_reset_gtmain(g_gtmain_mc_replay_list_menu);
    g_gtmain_mc_replay_list_cursor[0] = selected;
    return scroll_menu_sync_previous_gtmain(g_gtmain_mc_replay_list_menu);
}

#include "menu_context.h"
#include "player_pad.h"
#include "race_font.h"
#include "replay_file.h"
#include "gtmain_internal.h"

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtos_replay_delete_prompt[];
extern char k_gtos_replay_delete_prompt_negcon[];
#endif
typedef struct {
    short count;
    signed char id[24];
    unsigned char kind[24];
    short x[24];
    short y[24];
} Panel;

void scroll_menu_draw(int ot, void *m, int x, int y, int state, int bright, int record_layout, void *layout);
int menu_gray_color(int level);
int menu_pulse_channel(int channel, int scale);
int draw_spaced_text(int ot, int x, int y, int text, int spacing);
void gtmain_replay_usage_bar_draw(unsigned int *ot, int x, int y, int alpha, int index, int saving);
void font_set_face(int font);
void font_set_mode(int mode);
void font_set_tint(unsigned int rgb);

void replay_list_draw(int ot, int x, int y, int state, int fade, int replay_op, int show_size)
{
    Panel layout;
    signed char *idx;
#if !defined(VERSION_US) && !defined(VERSION_EU)
    unsigned char *alpha;
#endif
    Panel *lp;
    int i;
    int pad;
    int show_delete_prompt;
    char *prompt;

#if defined(VERSION_US) || defined(VERSION_EU)
    prompt = g_gtmain_loc_string_block + 0x135c;
#else
    prompt = k_gtos_replay_delete_prompt;
#endif
    pad = g_gtmain_menu_runner_ptr;
    show_delete_prompt = 0;
    lp = &layout;
    scroll_menu_draw((int)ot, g_gtmain_mc_replay_list_menu, x + 160, y + 62, state, fade, 1, lp);
    font_set_mode(2);
#if defined(VERSION_US) || defined(VERSION_EU)
    i = 0;
    idx = layout.id;
#else
    idx = layout.id;
    alpha = layout.kind;
    i = 0;
#endif
    for (;;) {
        int selected;
        if (*idx < 0)
            break;
        if (*idx == g_gtmain_mc_replay_list_menu[1]) {
            selected = 1;
#if defined(VERSION_US) || defined(VERSION_EU)
            font_set_mode(2);
            font_set_face(RACE_FONT_12);
            font_set_tint(menu_gray_color(fade >> 1));
#endif
            mc_replay_action_draw(ot, x + 160, y + 210, *idx, replay_op);
        } else {
            selected = 0;
        }
#if !defined(VERSION_US) && !defined(VERSION_EU)
        mc_replay_entry_draw(ot + 4, lp->x[i], lp->y[i], *alpha, *idx, selected, replay_op, show_size);
        idx++;
        alpha++;
#else
        mc_replay_entry_draw(ot + 4, layout.x[i], layout.y[i], layout.kind[i], *idx, selected, replay_op, show_size);
        idx++;
#endif
        i++;
    }
    if ((replay_op == 0) & (g_gtmain_replay_list_delete_active != 1)) {
        unsigned char *raw_pad;

        font_set_mode(0);
        font_set_tint(menu_gray_color(menu_pulse_channel(PULSE_CH_R, fade >> 1)));
        font_set_face(RACE_FONT_8);
        show_delete_prompt = 1;
        raw_pad = ((struct MenuContext *)pad)->pad_raw[0];
        if ((raw_pad[1] & 0xf0) == 0x20) {
#if defined(VERSION_US) || defined(VERSION_EU)
            prompt = g_gtmain_loc_string_block + 0x137b;
#else
            prompt = k_gtos_replay_delete_prompt_negcon;
#endif
        }
        draw_spaced_text(ot, x + 24, y + 44, (int)prompt, 0);
    }
    if (show_size != 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        gtmain_replay_usage_bar_draw(ot, x + 160, y + 190, fade, g_gtmain_mc_replay_list_menu[1], show_delete_prompt);
#else
        gtmain_replay_usage_bar_draw(ot, x + 160, y + 186, fade, g_gtmain_mc_replay_list_menu[1], show_delete_prompt);
#endif
    }
}
#ifndef VERSION_EU

#endif
#ifdef VERSION_EU

#endif

void mc_init_replay_blocks(char *buf, int max_blocks)
{
    int i;
    char **header = &g_gtmain_mc_replay_header_ptr;
    short *sector_link;
    g_gtmain_mc_replay_buf_ptr = buf;
    *header = (char *)&((ReplayFileHeader *)buf)->dir;
    g_gtmain_replay_folder_max_blocks = max_blocks;
    g_gtmain_replay_folder_blocks = 2;
    ((ReplayFileHeader *)buf)->dir.used_blocks = 0;
    ((ReplayFileHeader *)buf)->dir.count = 0;
    sector_link = ((ReplayDir *)*header)->fat;
    for (i = 0; i < 1024; i++) {
        *sector_link++ = 1024;
    }
}

int mc_select_replay_blocks(PadState *pad)
{
    int result;
    signed char *blocks;
    unsigned short pressed;
    unsigned short repeat;
    int max_blocks;
    int buttons;
    int prev_blocks;
    int next_blocks;

    result = -1;
    blocks = &g_gtmain_replay_folder_blocks;
    pressed = pad->trig;
    repeat = pad->rep;
    max_blocks = g_gtmain_replay_folder_max_blocks;
    buttons = pressed | repeat;
    prev_blocks = *blocks;
    next_blocks = menu_step_cursor(buttons, prev_blocks - 0x2, max_blocks - 0x1, 0x80, 0x20, 0, 0) + 2;
    *blocks = next_blocks;
    if ((buttons & 0x6000) != 0) {
        char **header = &g_gtmain_mc_replay_header_ptr;

        /* The byte after count holds the allocated card blocks. */
        ((ReplayDir *)*header)->after_count_padding = next_blocks;
        ((ReplayDir *)*header)->total_blocks = (((ReplayDir *)*header)->after_count_padding << 6) - 47;
        result = *blocks;
    }
    if ((buttons & 0x9000) != 0) {
        result = -2;
    }
    return result;
}

#if defined(VERSION_US) || defined(VERSION_EU)
#include "replay_blocks_draw.inc"
#else

#include "gtmain_internal.h"
#include "race_font.h"

extern unsigned char k_gtmain_replay_prompt_create_data[];
extern unsigned char k_gtmain_replay_prompt_select_blocks[];

int menu_palette_color(int index, int level);
int menu_gray_color(int level);
void draw_arrow_right(int ot, int x, int y, int color);
void draw_arrow_left(int ot, int x, int y, int color);
#if defined(VERSION_US) || defined(VERSION_EU)
void mc_draw_two_line_notice(void *, int, int, unsigned char *, unsigned char *, int);
#else
void mc_draw_two_line_notice(void *, int, int, unsigned char *, unsigned char *);
#endif
void font_set_face(int font);
void font_set_mode(int mode);
void font_set_tint(unsigned int rgb);
int font_string_width(int font, char *s);
int font_print_string(int ot, int x, int y, int text);
void mc_replay_blocks_draw(int ot, int x, int y, int state, int fade)
{
    char text[4] = "\0\0\0";
    signed char blocks;
    int width;
    int shade;

#if defined(VERSION_US) || defined(VERSION_EU)
    mc_draw_two_line_notice((void *)ot, x, y, k_gtmain_replay_prompt_create_data, k_gtmain_replay_prompt_create_data + 27, fade);
#else
    mc_draw_two_line_notice((void *)ot, x, y, k_gtmain_replay_prompt_create_data, k_gtmain_replay_prompt_select_blocks);
#endif
    blocks = g_gtmain_replay_folder_blocks;
    if (blocks >= 10) {
        text[0] = '1';
        text[1] = blocks - 10 + '0';
    } else {
        text[0] = blocks + '0';
    }
    font_set_mode(0);
    font_set_tint(menu_gray_color(fade >> 1));
    font_set_face(RACE_FONT_12);
    width = font_string_width(2, text);
    width = (width >> 1) - 160;
    font_print_string(ot, x - width, y + 150, (int)text);
    if (blink_on) {
        shade = menu_palette_color(0, fade);
        if (g_gtmain_replay_folder_blocks >= 3) {
            draw_arrow_left(ot, x + 138, y + 158, shade);
        }
        if (g_gtmain_replay_folder_blocks < g_gtmain_replay_folder_max_blocks) {
            draw_arrow_right(ot, x + 182, y + 158, shade);
        }
    }
}
#if !defined(VERSION_US) && !defined(VERSION_EU)

#endif
#endif
