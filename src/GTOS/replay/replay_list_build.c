#include "font/font_glyph.h"
#include "gt_config.h"
#include "region.h"
#include "audio/menu_sfx.h"
#include "memcard/mc_screen_enums.h"
#include "replay/replay_file.h"
#include "memcard/card_lists.h"
#include "../gtos_internal.h"
#include <stdio.h>
#include "ui/menu_context.h"
#include "input/player_pad.h"
#include "ui/ui_decls.h"
#include "memcard/mc_screen_state.h"
#include "../gtos_data_externs.h"

#if GT_LOCALE_WEST
static int s_replay_list_items;
#else
static struct ScrollMenuItem *s_replay_list_items;
#endif
static short s_replay_need_sectors;
static signed char s_replay_alloc_blocks;
static signed char s_replay_max_blocks;
static signed char s_replay_list_dirty;
static signed char s_replay_delete_chord;
static signed char s_replay_delete_tint;
static signed char s_replay_normal_mode;
static signed char s_replay_delete_filter;
static signed char s_replay_delete_anim;
static short s_replay_edit_slot;

#if GT_LOCALE_US
asm("\t.globl\tg_gtos_replay_list_entries_us\ng_gtos_replay_list_entries_us = s_replay_list_items\n"
    "\t.globl\tg_gtos_replay_list_items\ng_gtos_replay_list_items = s_replay_list_items\n"
    "\t.globl\tg_gtos_replay_need_sectors\ng_gtos_replay_need_sectors = s_replay_need_sectors\n"
    "\t.globl\tg_gtos_replay_selected_blocks_eu\ng_gtos_replay_selected_blocks_eu = s_replay_alloc_blocks\n"
    "\t.globl\tg_gtos_replay_alloc_blocks\ng_gtos_replay_alloc_blocks = s_replay_alloc_blocks\n"
    "\t.globl\tg_gtmain_eu_mc_replay_max_blocks\ng_gtmain_eu_mc_replay_max_blocks = s_replay_max_blocks\n"
    "\t.globl\tg_gtos_replay_max_blocks\ng_gtos_replay_max_blocks = s_replay_max_blocks\n"
    "\t.globl\tg_gtos_replay_has_new_slot_us\ng_gtos_replay_has_new_slot_us = s_replay_list_dirty\n"
    "\t.globl\tg_gtos_replay_list_dirty\ng_gtos_replay_list_dirty = s_replay_list_dirty\n"
    "\t.globl\tg_gtos_replay_delete_mode_us\ng_gtos_replay_delete_mode_us = s_replay_delete_chord\n"
    "\t.globl\tg_gtos_replay_delete_chord\ng_gtos_replay_delete_chord = s_replay_delete_chord\n"
    "\t.globl\tg_gtos_replay_delete_tint_us\ng_gtos_replay_delete_tint_us = s_replay_delete_tint\n"
    "\t.globl\tg_gtos_replay_delete_tint\ng_gtos_replay_delete_tint = s_replay_delete_tint\n"
    "\t.globl\tg_gtos_replay_delete_confirm_us\ng_gtos_replay_delete_confirm_us = s_replay_normal_mode\n"
    "\t.globl\tg_gtos_replay_normal_mode\ng_gtos_replay_normal_mode = s_replay_normal_mode\n"
    "\t.globl\tg_gtos_replay_dim_ineligible_us\ng_gtos_replay_dim_ineligible_us = s_replay_delete_filter\n"
    "\t.globl\tg_gtos_replay_delete_filter\ng_gtos_replay_delete_filter = s_replay_delete_filter\n"
    "\t.globl\tg_gtos_replay_delete_anim_us\ng_gtos_replay_delete_anim_us = s_replay_delete_anim\n"
    "\t.globl\tg_gtos_replay_delete_anim\ng_gtos_replay_delete_anim = s_replay_delete_anim\n"
    "\t.globl\tg_gtos_replay_selected_slot_us\ng_gtos_replay_selected_slot_us = s_replay_edit_slot\n"
    "\t.globl\tg_gtos_replay_edit_slot\ng_gtos_replay_edit_slot = s_replay_edit_slot\n");
#elif GT_LOCALE_EU
asm("\t.globl\tg_gtos_replay_list_entries_eu\ng_gtos_replay_list_entries_eu = s_replay_list_items\n"
    "\t.globl\tg_gtos_replay_list_items\ng_gtos_replay_list_items = s_replay_list_items\n"
    "\t.globl\tg_gtos_replay_required_blocks_eu\ng_gtos_replay_required_blocks_eu = s_replay_need_sectors\n"
    "\t.globl\tg_gtos_replay_need_sectors\ng_gtos_replay_need_sectors = s_replay_need_sectors\n"
    "\t.globl\tg_gtos_replay_selected_blocks_eu\ng_gtos_replay_selected_blocks_eu = s_replay_alloc_blocks\n"
    "\t.globl\tg_gtos_replay_alloc_blocks\ng_gtos_replay_alloc_blocks = s_replay_alloc_blocks\n"
    "\t.globl\tg_gtmain_eu_mc_replay_max_blocks\ng_gtmain_eu_mc_replay_max_blocks = s_replay_max_blocks\n"
    "\t.globl\tg_gtos_replay_max_blocks\ng_gtos_replay_max_blocks = s_replay_max_blocks\n"
    "\t.globl\tg_gtos_replay_has_new_slot_eu\ng_gtos_replay_has_new_slot_eu = s_replay_list_dirty\n"
    "\t.globl\tg_gtos_replay_list_dirty\ng_gtos_replay_list_dirty = s_replay_list_dirty\n"
    "\t.globl\tg_gtos_replay_delete_mode_eu\ng_gtos_replay_delete_mode_eu = s_replay_delete_chord\n"
    "\t.globl\tg_gtos_replay_delete_chord\ng_gtos_replay_delete_chord = s_replay_delete_chord\n"
    "\t.globl\tg_gtos_replay_delete_tint_eu\ng_gtos_replay_delete_tint_eu = s_replay_delete_tint\n"
    "\t.globl\tg_gtos_replay_delete_tint\ng_gtos_replay_delete_tint = s_replay_delete_tint\n"
    "\t.globl\tg_gtos_replay_delete_confirm_eu\ng_gtos_replay_delete_confirm_eu = s_replay_normal_mode\n"
    "\t.globl\tg_gtos_replay_normal_mode\ng_gtos_replay_normal_mode = s_replay_normal_mode\n"
    "\t.globl\tg_gtos_replay_dim_ineligible_eu\ng_gtos_replay_dim_ineligible_eu = s_replay_delete_filter\n"
    "\t.globl\tg_gtos_replay_delete_filter\ng_gtos_replay_delete_filter = s_replay_delete_filter\n"
    "\t.globl\tg_gtos_replay_delete_anim_eu\ng_gtos_replay_delete_anim_eu = s_replay_delete_anim\n"
    "\t.globl\tg_gtos_replay_delete_anim\ng_gtos_replay_delete_anim = s_replay_delete_anim\n"
    "\t.globl\tg_gtos_replay_selected_slot_eu\ng_gtos_replay_selected_slot_eu = s_replay_edit_slot\n"
    "\t.globl\tg_gtos_replay_edit_slot\ng_gtos_replay_edit_slot = s_replay_edit_slot\n");
#else
asm("\t.globl\tg_gtos_replay_list_items\ng_gtos_replay_list_items = s_replay_list_items\n"
    "\t.globl\tg_gtos_replay_need_sectors\ng_gtos_replay_need_sectors = s_replay_need_sectors\n"
    "\t.globl\tg_gtos_replay_alloc_blocks\ng_gtos_replay_alloc_blocks = s_replay_alloc_blocks\n"
    "\t.globl\tg_gtos_replay_max_blocks\ng_gtos_replay_max_blocks = s_replay_max_blocks\n"
    "\t.globl\tg_gtos_replay_list_dirty\ng_gtos_replay_list_dirty = s_replay_list_dirty\n"
    "\t.globl\tg_gtos_replay_delete_chord\ng_gtos_replay_delete_chord = s_replay_delete_chord\n"
    "\t.globl\tg_gtos_replay_delete_tint\ng_gtos_replay_delete_tint = s_replay_delete_tint\n"
    "\t.globl\tg_gtos_replay_normal_mode\ng_gtos_replay_normal_mode = s_replay_normal_mode\n"
    "\t.globl\tg_gtos_replay_delete_filter\ng_gtos_replay_delete_filter = s_replay_delete_filter\n"
    "\t.globl\tg_gtos_replay_delete_anim\ng_gtos_replay_delete_anim = s_replay_delete_anim\n"
    "\t.globl\tg_gtos_replay_edit_slot\ng_gtos_replay_edit_slot = s_replay_edit_slot\n");
#endif

#if !GT_LOCALE_US
#if !GT_LOCALE_EU


int replay_list_build(char *buffer, int size, int mode, int execMode, int course, int runMode)
{
    int n = 0;
    int i = 0;
    int kind = REPLAY_ROW_ENTRY_DISABLED;
    int count, freeBlocks, blocks, total, cursor;
    ReplayDir *header;

    size = (size + 127) & -128;
    s_replay_delete_chord = 0;
    s_replay_delete_tint = 0;
    s_replay_delete_filter = 0;
    s_replay_normal_mode = 0;
    s_replay_delete_anim = 0;
    g_gtos_replay_card_buf_ptr = buffer;
    g_gtos_replay_header_ptr = (char *)&((ReplayFileHeader *)buffer)->dir;
    s_replay_list_items = ((struct ReplayListBuffer *)buffer)->items;
    s_replay_need_sectors = size / 128;
    header = &((ReplayFileHeader *)buffer)->dir;
    freeBlocks = header->total_blocks - header->used_blocks;
    count = header->count;
    for (; i < count; ++i) {
        s_replay_list_items[n].flags = 8;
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
            kind = total < s_replay_need_sectors;
            break;
        }
        s_replay_list_items[n].param = kind;
        ++n;
    }
    cursor = n - 1;
    switch (mode) {
    case MC_REPLAY_OP_SAVE:
        if (n < 64) {
            s_replay_list_items[n].flags = 8;
            if (freeBlocks >= s_replay_need_sectors) {
                kind = REPLAY_ROW_NEW_FILE;
            } else {
                kind = REPLAY_ROW_NEW_FILE_FULL;
            }
            s_replay_list_items[n++].param = kind;
            ++cursor;
        }
        break;
    case MC_REPLAY_OP_DELETE:
    case MC_REPLAY_OP_RENAME:
        if (s_replay_list_dirty) {
            s_replay_list_items[n].flags = 8;
            s_replay_list_items[n++].param = REPLAY_ROW_OK;
        }
        cursor = n;
        break;
    case MC_REPLAY_OP_LOAD:
    case MC_REPLAY_OP_LOAD_GHOST:
    default:
        cursor = 0;
        break;
    }
    s_replay_list_items[n].flags = 8;
    s_replay_list_items[n++].param = REPLAY_ROW_EXIT;
    ((struct ScrollMenu *)g_gtos_replay_list_menu_state)->count = n;
    ((struct ScrollMenu *)g_gtos_replay_list_menu_state)->rows = n < 4 ? n : 3;
    ((struct ScrollMenu *)g_gtos_replay_list_menu_state)->items = s_replay_list_items;
    scroll_menu_reset_gtos((struct ScrollMenu *)g_gtos_replay_list_menu_state);
    ((struct ScrollMenu *)g_gtos_replay_list_menu_state)->selected = cursor;
    return scroll_menu_sync_previous_gtos((struct ScrollMenu *)g_gtos_replay_list_menu_state);
}
#endif
#endif

#if GT_LOCALE_US
struct ReplayHeader;

#define RLB_FUNC             replay_list_build
#define RLB_MENU             g_gtos_replay_list_menu_state
#define RLB_ENTRIES          s_replay_list_items
#define RLB_NEED_SECTORS     s_replay_need_sectors
#define RLB_HAS_NEW_SLOT     s_replay_list_dirty
#define RLB_DELETE_MODE      s_replay_delete_chord
#define RLB_DELETE_TINT      s_replay_delete_tint
#define RLB_DELETE_CONFIRM   s_replay_normal_mode
#define RLB_DIM_INELIGIBLE   s_replay_delete_filter
#define RLB_DELETE_ANIM_BYTE s_replay_delete_anim
#define RLB_WORK_BUF         g_gtos_us_replay_work_buf_ptr
#define RLB_HEADER_PTR       g_gtos_us_replay_header_ptr

#include "replay_list_build_west.inc"
#endif

#if GT_LOCALE_EU
struct ReplayHeader;

#define RLB_FUNC             replay_list_build
#define RLB_MENU             g_gtos_replay_list_menu_state
#define RLB_ENTRIES          s_replay_list_items
#define RLB_NEED_SECTORS     s_replay_need_sectors
#define RLB_HAS_NEW_SLOT     s_replay_list_dirty
#define RLB_DELETE_MODE      s_replay_delete_chord
#define RLB_DELETE_TINT      s_replay_delete_tint
#define RLB_DELETE_CONFIRM   s_replay_normal_mode
#define RLB_DIM_INELIGIBLE   s_replay_delete_filter
#define RLB_DELETE_ANIM_BYTE s_replay_delete_anim
#define RLB_WORK_BUF         g_gtos_eu_replay_work_buf_ptr
#define RLB_HEADER_PTR       g_gtos_eu_replay_header_ptr

#include "replay_list_build_west.inc"
#endif

/* Replay list: the memory card's replays as a scroll menu, the selected one's
   prompt, the delete-mode prompt and the card usage bar. */

struct ReplayMenuLayout {
    signed char scroll_header[2];
    signed char idx[24];
    unsigned char alpha[24];
    short x[24];
    short y[24];
    unsigned char pad_0[6];
};


#if GT_LOCALE_WEST
#define REPLAY_LIST_INIT_ITERS(i, ip, ap, layout) \
    (void)(ap); \
    (i) = 0; \
    (ip) = (layout).idx
#define REPLAY_LIST_PREP_PROMPT_FONT(fade) \
    font_set_mode(2); \
    font_set_face(FONT_FACE_12); \
    font_set_tint(menu_gray_color((fade) >> 1))
#define REPLAY_LIST_DRAW_ITEM(ot, layout, lp, i, ip, ap, selected, replay_op, show_usage) \
    replay_item_draw((ot) + 4, (layout).x[i], (layout).y[i], (layout).alpha[i], *(ip), (selected), (replay_op), (show_usage)); \
    (ip)++
#else
#define REPLAY_LIST_INIT_ITERS(i, ip, ap, layout) \
    (ip) = (layout).idx; \
    (ap) = (layout).alpha; \
    (i) = 0
#define REPLAY_LIST_PREP_PROMPT_FONT(fade) ((void)(fade))
#define REPLAY_LIST_DRAW_ITEM(ot, layout, lp, i, ip, ap, selected, replay_op, show_usage) \
    replay_item_draw((ot) + 4, (lp)->x[i], (lp)->y[i], *(ap), *(ip), (selected), (replay_op), (show_usage)); \
    (ip)++; \
    (ap)++
#endif

void replay_list_draw(int ot, int x, int y, int state, int fade, int replay_op, int show_usage)
{
    struct ReplayMenuLayout layout;
    signed char *ip;
    unsigned char *ap;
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
    REPLAY_LIST_INIT_ITERS(i, ip, ap, layout);
    for (;;) {
        int selected;
        if (*ip < 0)
            break;
        if (*ip == ((struct ScrollMenu *)g_gtos_replay_list_menu_state)->selected) {
            selected = 1;
            REPLAY_LIST_PREP_PROMPT_FONT(fade);
            replay_item_prompt_draw(ot, x + 160, y + 210, *ip, replay_op);
        } else {
            selected = 0;
        }
        REPLAY_LIST_DRAW_ITEM(ot, layout, lp, i, ip, ap, selected, replay_op, show_usage);
        i++;
    }
    if ((replay_op == 0) & (s_replay_delete_chord != 1)) {
        font_set_mode(0);
        font_set_tint(menu_gray_color(menu_pulse_channel(PULSE_CH_R, fade >> 1)));
        font_set_face(FONT_FACE_8);
        has_prompt = 1;
        if ((ctx->pad_raw[0][1] & 0xf0) == PAD_TYPE_NEGCON) {
            prompt = k_gtos_replay_delete_prompt_negcon;
        }
        draw_spaced_text(ot, x + 24, y + 44, prompt, 0);
    }
    if (show_usage != 0) {
        replay_usage_bar_draw(ot, x + 160, y + MC_REPLAY_USAGE_BAR_Y_OFF, fade, ((struct ScrollMenu *)g_gtos_replay_list_menu_state)->selected, has_prompt);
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
    *header = (char *)&((ReplayFileHeader *)buf)->dir;
    s_replay_max_blocks = max_blocks;
    s_replay_alloc_blocks = 2;
    ((ReplayFileHeader *)buf)->dir.used_blocks = 0;
    ((ReplayFileHeader *)buf)->dir.count = 0;
    slot = ((ReplayDir *)*header)->fat;
    for (i = 0; i < 1024; i++) {
        *slot++ = 1024;
    }
}

int mc_select_replay_blocks(PadState *pad)
{
    signed char *blocks = &s_replay_alloc_blocks;
    int sel;
    int buttons;
    int n;

    sel = -1;
    buttons = pad->trig | pad->rep;
    n = menu_step_value(buttons, *blocks - 2, s_replay_max_blocks - 1, 0x80, 0x20, MENU_SFX_CURSOR, 0) + 2;
    *blocks = n;
    if (buttons & 0x6000) {
        char **hp = &g_gtos_replay_header_ptr;

        /* The byte after count holds the allocated card blocks. */
        ((ReplayDir *)*hp)->card_blocks = n;
        ((ReplayDir *)*hp)->total_blocks = (((ReplayDir *)*hp)->card_blocks << 6) - 47;
        sel = *blocks;
    }
    if (buttons & 0x9000) {
        sel = -2;
    }
    return sel;
}

#if GT_LOCALE_WEST
#define REPLAY_ALLOC_BLOCKS_BYTE s_replay_alloc_blocks
#define REPLAY_MAX_BLOCKS        s_replay_max_blocks
#include "replay/replay_blocks_draw.inc"
#else
/* Memory card: draws the replay-save prompt with the chosen block count and
   left/right arrows while more or fewer blocks can be chosen. */


void mc_replay_blocks_draw(int ot, int x, int y, int screen_state, int fade)
{
    char text[4] = "\0\0\0";
    char blocks;
    int offset;
    int color;

    mc_draw_two_line_notice((unsigned int *)ot, x, y, (unsigned char *)k_gtos_jp_replay_create_prompt, (unsigned char *)k_gtos_jp_replay_select_blocks_prompt);
    blocks = s_replay_alloc_blocks;
    if (blocks >= 10) {
        text[0] = '1';
        text[1] = blocks + '0' - 10;
    } else {
        text[0] = blocks + '0';
    }
    font_set_mode(0);
    font_set_tint(menu_gray_color(fade >> 1));
    font_set_face(FONT_FACE_12);
    offset = (font_string_width(FONT_FACE_12, text) >> 1) - 160;
    font_print_string(ot, x - offset, y + 150, (int)text);
    if (blink_on) {
        color = menu_palette_color(0, fade);
        if (s_replay_alloc_blocks >= 3) {
            draw_arrow_left(ot, x + 138, y + 158, color);
        }
        if (s_replay_alloc_blocks < s_replay_max_blocks) {
            draw_arrow_right(ot, x + 182, y + 158, color);
        }
    }
}
#endif
