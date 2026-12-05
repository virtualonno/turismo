/* Pre-library .bss globals. */
#include "bss_layout.h"
#include "inst_bank.h"
#include "player_pad.h"
#include "spu_voice.h"
#include "credits.h"
#include "ot_layer.h"
#include "vsync_list.h"

union GtendInstBankStorage {
    struct InstBank header;
    unsigned char raw[0x800];
};

#if defined(VERSION_US) || defined(VERSION_EU)
#define GTEND_CREDIT_ITEM_COUNT 296
BSS_ASSERT(sizeof(CreditItem) * GTEND_CREDIT_ITEM_COUNT == 8288);
#else
#define GTEND_CREDIT_ITEM_COUNT 270
BSS_ASSERT(sizeof(CreditItem) * GTEND_CREDIT_ITEM_COUNT == 7560);
#endif

BSS_ASSERT(sizeof(CbNode) == 16);
BSS_ASSERT(sizeof(PadState) == 74);
BSS_ASSERT(sizeof(union GtendInstBankStorage) == 0x800);
BSS_ASSERT(BSS_OFFSETOF(struct InstBank, samples) == 28);
BSS_ASSERT(sizeof(OtLayer) == 28);
BSS_ASSERT(sizeof(CreditItem) == 28);
BSS_ASSERT(BSS_OFFSETOF(CreditItem, x) == 4);

static CbNode g_gtend_spu_vsync_cb_node;
static PadState ending_pad;
static union GtendInstBankStorage inst_bank;
static int g_gtend_movie_display_buf;
static int movie_area;
static OtLayer g_gtend_ending_ot_layer;
static int g_gtend_draw_timer_event;
static CreditItem credit_items[GTEND_CREDIT_ITEM_COUNT];
static int credits_first;
static int credits_scroll;
static int credits_hold;
static int s_gtend_credits_hold_gap;

asm("\t.globl\tg_gtend_spu_vsync_cb_node\n"
    "\t.globl\tending_pad\n"
    "\t.globl\tinst_bank\n"
    "\t.globl\tg_gtend_sfx_entry_table\n"
    "g_gtend_sfx_entry_table = inst_bank + 28\n"
    "\t.globl\tg_gtend_movie_display_buf\n"
    "\t.globl\tmovie_area\n"
    "\t.globl\tg_gtend_ending_ot_layer\n"
    "\t.globl\tg_gtend_draw_timer_event\n"
    "\t.globl\tcredit_items\n"
    "\t.globl\tg_gtend_credit_items_storage\n"
    "g_gtend_credit_items_storage = credit_items + 4\n"
    "\t.globl\tcredits_first\n"
    "\t.globl\tcredits_scroll\n"
    "\t.globl\tcredits_hold\n");
