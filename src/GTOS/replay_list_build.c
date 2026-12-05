#include "mc_screen_enums.h"
#include "replay_file.h"
#include "scroll_menu.h"
#include "gtos_internal.h"

#ifndef VERSION_US
#ifndef VERSION_EU
#include <stdio.h>

extern char g_gtos_replay_list_menu_state[];
extern struct ScrollMenuItem *g_gtos_replay_list_items;
extern short g_gtos_replay_need_sectors;
extern signed char g_gtos_replay_list_dirty;
extern signed char g_gtos_replay_delete_chord;
extern int g_gtos_replay_delete_tint;
extern int g_gtos_replay_normal_mode;
extern int g_gtos_replay_delete_filter;
extern char g_gtos_replay_delete_anim[];
extern char *g_gtos_replay_header_ptr, *g_gtos_replay_card_buf_ptr;
void scroll_menu_reset_gtos(struct ScrollMenu *menu);
int scroll_menu_sync_previous_gtos(struct ScrollMenu *menu);

int replay_list_build(char *buffer, int size, int mode, int execMode, int course, int runMode)
{
    int n = 0;
    int i = 0;
    int kind = REPLAY_ROW_ENTRY_DISABLED;
    int count, freeBlocks, blocks, total, cursor;
    ReplayDir *header;

    size = (size + 127) & -128;
    g_gtos_replay_delete_chord = 0;
    *(char *)&g_gtos_replay_delete_tint = 0;
    *(char *)&g_gtos_replay_delete_filter = 0;
    *(char *)&g_gtos_replay_normal_mode = 0;
    g_gtos_replay_delete_anim[0] = 0;
    g_gtos_replay_card_buf_ptr = buffer;
    g_gtos_replay_header_ptr = buffer + 512;
    g_gtos_replay_list_items = (struct ScrollMenuItem *)(buffer + 0x1e000);
    g_gtos_replay_need_sectors = size / 128;
    header = (ReplayDir *)(buffer + 512);
    freeBlocks = header->total_blocks - header->used_blocks;
    count = header->count;
    for (; i < count; ++i) {
        g_gtos_replay_list_items[n].flags = 8;
        blocks = ((ReplayDir *)g_gtos_replay_header_ptr)->entries[i].blocks;
        switch (mode) {
        case MC_REPLAY_OP_LOAD_GHOST:
            kind = (((ReplayDir *)g_gtos_replay_header_ptr)->entries[i].exec_mode != execMode) | (((ReplayDir *)g_gtos_replay_header_ptr)->entries[i].course != course) | (((ReplayDir *)g_gtos_replay_header_ptr)->entries[i].run_mode != runMode);
            printf(" %d : exec mode %d\n", i, ((ReplayDir *)g_gtos_replay_header_ptr)->entries[i].exec_mode);
            printf("      run mode %d\n", ((ReplayDir *)g_gtos_replay_header_ptr)->entries[i].run_mode);
            printf("      course %d\n", ((ReplayDir *)g_gtos_replay_header_ptr)->entries[i].course);
            break;
        case MC_REPLAY_OP_DELETE:
        case MC_REPLAY_OP_RENAME:
        case MC_REPLAY_OP_LOAD:
            kind = REPLAY_ROW_ENTRY_OK;
            break;
        case MC_REPLAY_OP_SAVE:
            total = freeBlocks + blocks;
            kind = total < g_gtos_replay_need_sectors;
            break;
        }
        g_gtos_replay_list_items[n].param = kind;
        ++n;
    }
    cursor = n - 1;
    switch (mode) {
    case MC_REPLAY_OP_SAVE:
        if (n < 64) {
            g_gtos_replay_list_items[n].flags = 8;
            if (freeBlocks >= g_gtos_replay_need_sectors) {
                kind = REPLAY_ROW_NEW_FILE;
            } else {
                kind = REPLAY_ROW_NEW_FILE_FULL;
            }
            g_gtos_replay_list_items[n++].param = kind;
            ++cursor;
        }
        break;
    case MC_REPLAY_OP_DELETE:
    case MC_REPLAY_OP_RENAME:
        if (g_gtos_replay_list_dirty) {
            g_gtos_replay_list_items[n].flags = 8;
            g_gtos_replay_list_items[n++].param = REPLAY_ROW_OK;
        }
        cursor = n;
        break;
    case MC_REPLAY_OP_LOAD:
    case MC_REPLAY_OP_LOAD_GHOST:
    default:
        cursor = 0;
        break;
    }
    g_gtos_replay_list_items[n].flags = 8;
    g_gtos_replay_list_items[n++].param = REPLAY_ROW_EXIT;
    ((struct ScrollMenu *)g_gtos_replay_list_menu_state)->count = n;
    ((struct ScrollMenu *)g_gtos_replay_list_menu_state)->rows = n < 4 ? n : 3;
    ((struct ScrollMenu *)g_gtos_replay_list_menu_state)->items = g_gtos_replay_list_items;
    scroll_menu_reset_gtos((struct ScrollMenu *)g_gtos_replay_list_menu_state);
    ((struct ScrollMenu *)g_gtos_replay_list_menu_state)->selected = cursor;
    return scroll_menu_sync_previous_gtos((struct ScrollMenu *)g_gtos_replay_list_menu_state);
}
#endif
#endif

#ifdef VERSION_US
struct ReplayHeader;
extern char g_gtos_replay_list_menu_state[];
extern int g_gtos_opt_flags_or_replay_entries;
extern short g_gtos_replay_need_sectors;
extern signed char g_gtos_replay_has_new_slot_us;
extern int g_gtos_replay_delete_mode_us;
extern int g_gtos_replay_delete_tint_us;
extern int g_gtos_replay_delete_confirm_us;
extern int g_gtos_replay_dim_ineligible_us;
extern unsigned char g_gtos_replay_delete_anim_us;
extern char *g_gtos_us_replay_work_buf_ptr;
extern struct ReplayHeader *g_gtos_us_replay_header_ptr;

#define RLB_FUNC             replay_list_build
#define RLB_MENU             g_gtos_replay_list_menu_state
#define RLB_ENTRIES          g_gtos_opt_flags_or_replay_entries
#define RLB_NEED_SECTORS     g_gtos_replay_need_sectors
#define RLB_HAS_NEW_SLOT     g_gtos_replay_has_new_slot_us
#define RLB_DELETE_MODE      g_gtos_replay_delete_mode_us
#define RLB_DELETE_TINT      g_gtos_replay_delete_tint_us
#define RLB_DELETE_CONFIRM   g_gtos_replay_delete_confirm_us
#define RLB_DIM_INELIGIBLE   g_gtos_replay_dim_ineligible_us
#define RLB_DELETE_ANIM_BYTE g_gtos_replay_delete_anim_us
#define RLB_WORK_BUF         g_gtos_us_replay_work_buf_ptr
#define RLB_HEADER_PTR       g_gtos_us_replay_header_ptr

#include "replay_list_build_west.h"
#endif

#ifdef VERSION_EU
struct ReplayHeader;
extern char g_gtos_replay_list_menu_state[];
extern int g_gtos_replay_list_entries_eu;
extern short g_gtos_replay_required_blocks_eu;
extern signed char g_gtos_replay_has_new_slot_eu;
extern int g_gtos_replay_delete_mode_eu;
extern int g_gtos_replay_delete_tint_eu;
extern int g_gtos_replay_delete_confirm_eu;
extern int g_gtos_replay_dim_ineligible_eu;
extern char g_gtos_replay_delete_anim_eu[];
extern char *g_gtos_eu_replay_work_buf_ptr;
extern struct ReplayHeader *g_gtos_eu_replay_header_ptr;

#define RLB_FUNC             replay_list_build
#define RLB_MENU             g_gtos_replay_list_menu_state
#define RLB_ENTRIES          g_gtos_replay_list_entries_eu
#define RLB_NEED_SECTORS     g_gtos_replay_required_blocks_eu
#define RLB_HAS_NEW_SLOT     g_gtos_replay_has_new_slot_eu
#define RLB_DELETE_MODE      g_gtos_replay_delete_mode_eu
#define RLB_DELETE_TINT      g_gtos_replay_delete_tint_eu
#define RLB_DELETE_CONFIRM   g_gtos_replay_delete_confirm_eu
#define RLB_DIM_INELIGIBLE   g_gtos_replay_dim_ineligible_eu
#define RLB_DELETE_ANIM_BYTE (g_gtos_replay_delete_anim_eu[0])
#define RLB_WORK_BUF         g_gtos_eu_replay_work_buf_ptr
#define RLB_HEADER_PTR       g_gtos_eu_replay_header_ptr

#include "replay_list_build_west.h"
#endif

#include "menu_context.h"
#include "player_pad.h"
#include "replay_file.h"
#include "scroll_menu.h"
#include "gtos_internal.h"
/* Replay list: the memory card's replays as a scroll menu, the selected one's
   prompt, the delete-mode prompt and the card usage bar. */

struct ReplayMenuLayout {
    signed char scroll_header[2];
    signed char idx[24];
    unsigned char alpha[24];
    short x[24];
    short y[24];
    short pad[3];
};

extern char k_gtos_replay_delete_prompt_negcon[];

int menu_gray_color(int gray);
int menu_pulse_channel(int channel, int scale);
int draw_spaced_text(int ot, int x, int y, int text, int spacing);
void replay_item_draw(int ot, int x, int y, int alpha, int item, int selected, int mode, int show_sectors);
void font_set_face(int font);
void font_set_mode(int code);
void font_set_tint(unsigned int rgb);

void replay_list_draw(int ot, int x, int y, int state, int fade, int replay_op, int show_usage)
{
    struct ReplayMenuLayout layout;
    signed char *ip;
#if !defined(VERSION_US) && !defined(VERSION_EU)
    unsigned char *ap;
#endif
    struct ReplayMenuLayout *lp;
    int i;
    struct MenuContext *ctx;
    int has_prompt;
    char *prompt;

    prompt = k_gtos_replay_delete_prompt;
    ctx = (struct MenuContext *)g_gtos_active_menu_ctx;
    has_prompt = 0;
    lp = &layout;
    scroll_menu_draw(ot, (struct ScrollMenu *)g_gtos_replay_list_menu_state, x + 160, y + 62, state, fade, 1, (ScrollMenuLayout *)lp);
    font_set_mode(2);
#if defined(VERSION_US) || defined(VERSION_EU)
    i = 0;
    ip = layout.idx;
#else
    ip = layout.idx;
    ap = layout.alpha;
    i = 0;
#endif
    for (;;) {
        int selected;
        if (*ip < 0)
            break;
        if (*ip == ((struct ScrollMenu *)g_gtos_replay_list_menu_state)->selected) {
            selected = 1;
#if defined(VERSION_US) || defined(VERSION_EU)
            font_set_mode(2);
            font_set_face(2);
            font_set_tint(menu_gray_color(fade >> 1));
#endif
            replay_item_prompt_draw(ot, x + 160, y + 210, *ip, replay_op);
        } else {
            selected = 0;
        }
#if !defined(VERSION_US) && !defined(VERSION_EU)
        replay_item_draw(ot + 4, lp->x[i], lp->y[i], *ap, *ip, selected, replay_op, show_usage);
        ip++;
        ap++;
#else
        replay_item_draw(ot + 4, layout.x[i], layout.y[i], layout.alpha[i], *ip, selected, replay_op, show_usage);
        ip++;
#endif
        i++;
    }
    if ((replay_op == 0) & (g_gtos_replay_delete_chord != 1)) {
        font_set_mode(0);
        font_set_tint(menu_gray_color(menu_pulse_channel(PULSE_CH_R, fade >> 1)));
        font_set_face(1);
        has_prompt = 1;
        if ((ctx->pad_raw[0][1] & 0xf0) == PAD_TYPE_NEGCON) {
            prompt = k_gtos_replay_delete_prompt_negcon;
        }
        draw_spaced_text(ot, x + 24, y + 44, prompt, 0);
    }
    if (show_usage != 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        replay_usage_bar_draw(ot, x + 160, y + 190, fade, ((struct ScrollMenu *)g_gtos_replay_list_menu_state)->selected, has_prompt);
#else
        replay_usage_bar_draw(ot, x + 160, y + 186, fade, ((struct ScrollMenu *)g_gtos_replay_list_menu_state)->selected, has_prompt);
#endif
    }
}

/* Replay save: sets up the replay header in the card buffer, and the block count the
   player chooses from 2 up to max_blocks. */

void replay_blocks_init(char *buf, int max_blocks)
{
    int i;
    /* local pointer keeps header write addressed off its own base register */
    char **header = &g_gtos_replay_header_ptr;
    short *slot;

    g_gtos_replay_card_buf_ptr = buf;
    *header = buf + 512;
    g_gtos_replay_max_blocks = max_blocks;
    g_gtos_replay_alloc_blocks = 2;
    ((ReplayFileHeader *)buf)->dir.used_blocks = 0;
    buf[512] = 0;
    slot = (short *)(*header + 3336);
    for (i = 0; i < 1024; i++) {
        *slot++ = 1024;
    }
}

int mc_select_replay_blocks(PadState *pad)
{
    signed char *blocks = &g_gtos_replay_alloc_blocks;
    int sel;
    int buttons;
    int n;

    sel = -1;
    buttons = pad->trig | pad->rep;
    n = menu_step_value(buttons, *blocks - 2, g_gtos_replay_max_blocks - 1, 0x80, 0x20, 0, 0) + 2;
    *blocks = n;
    if (buttons & 0x6000) {
        char **hp = &g_gtos_replay_header_ptr;

        (*hp)[1] = n;
        ((ReplayDir *)*hp)->total_blocks = (((unsigned char *)*hp)[1] << 6) - 47;
        sel = *blocks;
    }
    if (buttons & 0x9000) {
        sel = -2;
    }
    return sel;
}

#if defined(VERSION_US) || defined(VERSION_EU)
#include "replay_blocks_draw.inc"
#else
/* Memory card: draws the replay-save prompt with the chosen block count and
   left/right arrows while more or fewer blocks can be chosen. */
#include "gtos_internal.h"

extern char k_gtos_jp_replay_create_prompt[];
extern char k_gtos_jp_replay_select_blocks_prompt[];
int menu_palette_color(int index, int level);
int menu_gray_color(int gray);
void mc_draw_two_line_notice(void *ot, int x, int y, unsigned char *first, unsigned char *second);
void font_set_face(int font);
void font_set_mode(int code);
void font_set_tint(unsigned int rgb);
int font_string_width(int font, char *s);
int font_print_string(int ot, int x, int y, int str);

void mc_replay_blocks_draw(int ot, int x, int y, int screen_state, int fade)
{
    char text[4] = "\0\0\0";
    char blocks;
    int offset;
    int color;

    mc_draw_two_line_notice((void *)ot, x, y, (unsigned char *)k_gtos_jp_replay_create_prompt, (unsigned char *)k_gtos_jp_replay_select_blocks_prompt);
    blocks = g_gtos_replay_alloc_blocks;
    if (blocks >= 10) {
        text[0] = '1';
        text[1] = blocks + '0' - 10;
    } else {
        text[0] = blocks + '0';
    }
    font_set_mode(0);
    font_set_tint(menu_gray_color(fade >> 1));
    font_set_face(2);
    offset = (font_string_width(2, text) >> 1) - 160;
    font_print_string(ot, x - offset, y + 150, (int)text);
    if (blink_on) {
        color = menu_palette_color(0, fade);
        if (g_gtos_replay_alloc_blocks >= 3) {
            draw_arrow_left(ot, x + 138, y + 158, color);
        }
        if (g_gtos_replay_alloc_blocks < g_gtos_replay_max_blocks) {
            draw_arrow_right(ot, x + 182, y + 158, color);
        }
    }
}
#endif
