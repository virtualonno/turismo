/* GTMENU Western low .bss globals. */
#include "bss_layout.h"
#include "spu_voice.h"
#include "sequencer.h"
#include "vsync_list.h"

struct GtmenuLowBss {
    char cd_root_buf[0x800];
    unsigned char car_list_primary[16];
    unsigned char car_list_secondary[16];
    unsigned char car_list_item_copy[24];
    struct VSyncNode sound_vsync_node;
    int bgm_current;
    short bgm_volume;
    short se_volume;
    int sfx_desc_offset;
    unsigned char sfx_desc_offset_gap[4];
    struct VoiceDesc sfx_voice_desc;
    struct GtosSequence bgm_seq;
    char inst_bank_buf[0x2800];
    int inst_bank;
    unsigned char inst_bank_gap[4];
    int car_db_ptr;
    int used_car_lot_ptr;
    short trade_input_delay;
    short trade_selected_opt;
    short trade_page_state;
    unsigned char trade_mc_req[6];
    unsigned char trade_opt_boxes[8];
    unsigned char trade_opt_first_box[4];
    unsigned char trade_selected_car[72];
    unsigned char trade_price_info[16];
    char *trade_save_buf_ptr;
    unsigned char trade_save_buf_ptr_gap[4];
    int trade_list_rect_lo;
    int trade_list_rect_hi;
    int trade_prev_handler;
    unsigned char trade_prev_handler_gap[4];
    char part_full_buf[128];
};

BSS_ASSERT(sizeof(struct VSyncNode) == 16);
BSS_ASSERT(sizeof(struct VoiceDesc) == 16);
BSS_ASSERT(sizeof(struct GtosSequence) == 680);
BSS_ASSERT(sizeof(struct GtmenuLowBss) == 0x3428);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuLowBss, inst_bank_buf) == 0x0b10);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuLowBss, inst_bank) == 0x3310);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuLowBss, trade_input_delay) == 0x3320);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuLowBss, part_full_buf) == 0x33a8);

static struct GtmenuLowBss s_gtmenu_low_bss;

asm(
    "\t.globl\tg_gtmenu_west_cd_root_buf\ng_gtmenu_west_cd_root_buf = s_gtmenu_low_bss\n"
    "\t.globl\tg_gtmenu_car_list_primary\ng_gtmenu_car_list_primary = s_gtmenu_low_bss + 0x0800\n"
    "\t.globl\tg_gtmenu_car_list_secondary\ng_gtmenu_car_list_secondary = s_gtmenu_low_bss + 0x0810\n"
    "\t.globl\tg_gtmenu_car_list_item_copy\ng_gtmenu_car_list_item_copy = s_gtmenu_low_bss + 0x0820\n"
    "\t.globl\tsound_vsync_node\nsound_vsync_node = s_gtmenu_low_bss + 0x0838\n"
    "\t.globl\tbgm_current\nbgm_current = s_gtmenu_low_bss + 0x0848\n"
    "\t.globl\tbgm_volume\nbgm_volume = s_gtmenu_low_bss + 0x084c\n"
    "\t.globl\tse_volume\nse_volume = s_gtmenu_low_bss + 0x084e\n"
    "\t.globl\tg_gtmenu_west_sfx_desc_offset\ng_gtmenu_west_sfx_desc_offset = s_gtmenu_low_bss + 0x0850\n"
    "\t.globl\tg_gtmenu_sfx_voice_desc\ng_gtmenu_sfx_voice_desc = s_gtmenu_low_bss + 0x0858\n"
    "\t.globl\tbgm_seq\nbgm_seq = s_gtmenu_low_bss + 0x0868\n"
    "\t.globl\tinst_bank_buf\ninst_bank_buf = s_gtmenu_low_bss + 0x0b10\n"
    "\t.globl\tinst_bank\ninst_bank = s_gtmenu_low_bss + 0x3310\n"
    "\t.globl\tg_gtmenu_car_db_ptr\ng_gtmenu_car_db_ptr = s_gtmenu_low_bss + 0x3318\n"
    "\t.globl\tg_gtmenu_used_car_lot_ptr\ng_gtmenu_used_car_lot_ptr = s_gtmenu_low_bss + 0x331c\n"
    "\t.globl\tg_gtmenu_trade_input_delay\ng_gtmenu_trade_input_delay = s_gtmenu_low_bss + 0x3320\n"
    "\t.globl\tg_gtmenu_trade_selected_opt\ng_gtmenu_trade_selected_opt = s_gtmenu_low_bss + 0x3322\n"
    "\t.globl\tg_gtmenu_trade_page_state\ng_gtmenu_trade_page_state = s_gtmenu_low_bss + 0x3324\n"
    "\t.globl\tg_gtmenu_trade_mc_req\ng_gtmenu_trade_mc_req = s_gtmenu_low_bss + 0x3326\n"
    "\t.globl\tg_gtmenu_trade_opt_boxes\ng_gtmenu_trade_opt_boxes = s_gtmenu_low_bss + 0x332c\n"
    "\t.globl\tg_gtmenu_trade_opt_box1\ng_gtmenu_trade_opt_box1 = s_gtmenu_low_bss + 0x3334\n"
    "\t.globl\tg_gtmenu_trade_selected_car\ng_gtmenu_trade_selected_car = s_gtmenu_low_bss + 0x3338\n"
    "\t.globl\tg_gtmenu_trade_price_info\ng_gtmenu_trade_price_info = s_gtmenu_low_bss + 0x3380\n"
    "\t.globl\tg_gtmenu_trade_save_buf_ptr\ng_gtmenu_trade_save_buf_ptr = s_gtmenu_low_bss + 0x3390\n"
    "\t.globl\tg_gtmenu_trade_list_rect_lo\ng_gtmenu_trade_list_rect_lo = s_gtmenu_low_bss + 0x3398\n"
    "\t.globl\tg_gtmenu_trade_list_rect_hi\ng_gtmenu_trade_list_rect_hi = s_gtmenu_low_bss + 0x339c\n"
    "\t.globl\tg_gtmenu_trade_prev_handler\ng_gtmenu_trade_prev_handler = s_gtmenu_low_bss + 0x33a0\n"
    "\t.globl\tg_gtmenu_west_part_full_buf\ng_gtmenu_west_part_full_buf = s_gtmenu_low_bss + 0x33a8\n"
);
