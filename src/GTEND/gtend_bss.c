/* GTEND pre-library .bss globals. */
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
struct GtendCdSpuBssWest {
    unsigned char **cd_ring_ptrs;
    unsigned char *cd_ring_write_ptr;
    int cd_ring_write_idx;
    int cd_ring_ready_count;
    int cd_ring_sectors_left;
    struct SpuVoiceState spu_voice_mgr;
    unsigned char spu_voice_tail_gap[8];
};
BSS_ASSERT(sizeof(CreditItem) * GTEND_CREDIT_ITEM_COUNT == 8288);
BSS_ASSERT(sizeof(struct GtendCdSpuBssWest) == 996);
BSS_ASSERT(BSS_OFFSETOF(struct GtendCdSpuBssWest, spu_voice_mgr) == 20);
#else
#define GTEND_CREDIT_ITEM_COUNT 270
struct GtendCdSpuBssJp {
    int stream_dat_lba;
    unsigned char **cd_ring_ptrs;
    unsigned char *cd_ring_write_ptr;
    int cd_ring_write_idx;
    int cd_ring_ready_count;
    int cd_ring_sectors_left;
    struct SpuVoiceState spu_voice_mgr;
    unsigned char spu_voice_tail_gap[8];
};
BSS_ASSERT(sizeof(CreditItem) * GTEND_CREDIT_ITEM_COUNT == 7560);
BSS_ASSERT(sizeof(struct GtendCdSpuBssJp) == 1000);
BSS_ASSERT(BSS_OFFSETOF(struct GtendCdSpuBssJp, spu_voice_mgr) == 24);
#endif

BSS_ASSERT(sizeof(CbNode) == 16);
BSS_ASSERT(sizeof(PadState) == 74);
BSS_ASSERT(sizeof(union GtendInstBankStorage) == 0x800);
BSS_ASSERT(BSS_OFFSETOF(struct InstBank, samples) == 28);
BSS_ASSERT(sizeof(OtLayer) == 28);
BSS_ASSERT(sizeof(CreditItem) == 28);
BSS_ASSERT(BSS_OFFSETOF(CreditItem, x) == 4);
BSS_ASSERT(sizeof(struct SpuVoiceState) == 968);
BSS_ASSERT(BSS_OFFSETOF(struct SpuVoiceState, reverb_configured) == 1);
BSS_ASSERT(BSS_OFFSETOF(struct SpuVoiceState, dirty_rev) == 2);
BSS_ASSERT(BSS_OFFSETOF(struct SpuVoiceState, voices) == 8);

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

#if defined(VERSION_US) || defined(VERSION_EU)
static struct GtendCdSpuBssWest s_gtend_cd_spu_bss;
#else
static struct GtendCdSpuBssJp s_gtend_cd_spu_bss;
#endif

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
    "\t.globl\tcredits_hold\n"
#if defined(VERSION_US) || defined(VERSION_EU)
    "\t.globl\tg_gtend_cd_ring_ptrs\n"
    "g_gtend_cd_ring_ptrs = s_gtend_cd_spu_bss\n"
    "\t.globl\tg_gtend_cd_ring_write_ptr\n"
    "g_gtend_cd_ring_write_ptr = s_gtend_cd_spu_bss + 4\n"
    "\t.globl\tg_gtend_cd_ring_write_idx\n"
    "g_gtend_cd_ring_write_idx = s_gtend_cd_spu_bss + 8\n"
    "\t.globl\tg_gtend_cd_ring_ready_count\n"
    "g_gtend_cd_ring_ready_count = s_gtend_cd_spu_bss + 12\n"
    "\t.globl\tg_gtend_cd_ring_sectors_left\n"
    "g_gtend_cd_ring_sectors_left = s_gtend_cd_spu_bss + 16\n"
    "\t.globl\tg_gtend_spu_voice_mgr\n"
    "g_gtend_spu_voice_mgr = s_gtend_cd_spu_bss + 20\n"
    "\t.globl\tg_gtend_spu_reverb_active\n"
    "g_gtend_spu_reverb_active = s_gtend_cd_spu_bss + 21\n"
    "\t.globl\tg_gtend_spu_reverb_dirty\n"
    "g_gtend_spu_reverb_dirty = s_gtend_cd_spu_bss + 22\n"
    "\t.globl\tg_gtend_spu_voices\n"
    "g_gtend_spu_voices = s_gtend_cd_spu_bss + 28\n"
#else
    "\t.globl\tg_gtend_stream_dat_lba\n"
    "g_gtend_stream_dat_lba = s_gtend_cd_spu_bss\n"
    "\t.globl\tg_gtend_cd_ring_ptrs\n"
    "g_gtend_cd_ring_ptrs = s_gtend_cd_spu_bss + 4\n"
    "\t.globl\tg_gtend_cd_ring_write_ptr\n"
    "g_gtend_cd_ring_write_ptr = s_gtend_cd_spu_bss + 8\n"
    "\t.globl\tg_gtend_cd_ring_write_idx\n"
    "g_gtend_cd_ring_write_idx = s_gtend_cd_spu_bss + 12\n"
    "\t.globl\tg_gtend_cd_ring_ready_count\n"
    "g_gtend_cd_ring_ready_count = s_gtend_cd_spu_bss + 16\n"
    "\t.globl\tg_gtend_cd_ring_sectors_left\n"
    "g_gtend_cd_ring_sectors_left = s_gtend_cd_spu_bss + 20\n"
    "\t.globl\tg_gtend_spu_voice_mgr\n"
    "g_gtend_spu_voice_mgr = s_gtend_cd_spu_bss + 24\n"
    "\t.globl\tg_gtend_spu_reverb_active\n"
    "g_gtend_spu_reverb_active = s_gtend_cd_spu_bss + 25\n"
    "\t.globl\tg_gtend_spu_reverb_dirty\n"
    "g_gtend_spu_reverb_dirty = s_gtend_cd_spu_bss + 26\n"
    "\t.globl\tg_gtend_spu_voices\n"
    "g_gtend_spu_voices = s_gtend_cd_spu_bss + 32\n"
#endif
);
