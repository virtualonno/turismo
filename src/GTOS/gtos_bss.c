/* GTOS low .bss globals. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libcd.h>
#include "bss_layout.h"
#include "inst_bank.h"
#include "ordering_table.h"
#include "player_pad.h"
#include "sequencer.h"
#include "spu_voice.h"
#include "callback.h"

union GtosSfxInstBankStorage {
    struct InstBank header;
    unsigned char raw[0x800];
};

struct GtosLowPrefix {
    CbNode sound_node;
    PadState title_pad_state;
    unsigned char title_pad_gap[6];
    struct OtNode fade_ot_node;
    unsigned char fade_ot_tail_gap[4];
    DISPENV intro_dispenvs[4];
    short intro_disp_idx;
    short intro_decode_idx;
    short intro_flip_pending;
    short intro_vsync_ticks;
    union GtosSfxInstBankStorage sfx_inst_bank;
    u_long *still_slice_buf;
    int still_slice_words;
    volatile int still_slices_remaining;
    unsigned char still_slices_gap[4];
    RECT still_upload_rect;
    struct OtNode title_ot_node;
    unsigned char title_ot_tail_gap[4];
};

struct GtosArcadeSeqState {
    int seq_inst_bank;
    unsigned char seq_inst_bank_gap[4];
    struct GtosSequence bgm_sequence;
    struct SeqBank *seq_bank;
    signed char seq_playing;
    unsigned char seq_playing_gap[3];
};

struct GtosCarcadePreviewState {
    void *carcade_index;
    unsigned char carcade_index_gap[4];
    CdlFILE carcade_cd_file;
    int carcade_read_state;
    int carcade_base_lba;
    signed char carcade_load_slot;
    signed char carcade_load_part;
    short car_preview_selected;
    signed char car_preview_ready[2];
    short car_preview_stage;
    void *preview_movie_disp_buf;
    void *preview_movie_dec_buf;
    signed char arcade_exit_action;
    signed char arcade_xa_active;
    short carcade_bank_status;
    signed char mc_bg_tint_mode;
    unsigned char mc_bg_tint_mode_gap[3];
};

struct GtosSettingListState {
    unsigned int new_slot_idx;
    void *records_ptr;
    void *menu_entries;
    signed char *entry_flags;
    unsigned char ui_flags;
    signed char delete_mode;
    signed char delete_anim;
    unsigned char delete_anim_gap[5];
    char name_buf[24];
};

struct GtosReplayListState {
    void *list_items;
    short need_sectors;
    signed char alloc_blocks;
    signed char max_blocks;
    signed char list_dirty;
    signed char delete_chord;
    signed char delete_tint;
    signed char normal_mode;
    signed char delete_filter;
    signed char delete_anim;
    short edit_slot;
    int exit_timer;
};

struct GtosPadConfigState {
    unsigned char clear_information_selection;
    unsigned char clear_information_count[3];
    void *pad_cfg_raw_bufs[2];
    unsigned char pad_cfg_dev_kind[2];
    signed char pad_cfg_edit_focus;
    unsigned char negcon_calib_lo;
    unsigned char negcon_calib_hi;
    unsigned char negcon_calib_hi_gap[3];
};

struct GtosCdRingState {
    int *ptrs;
    int cur_dst;
    int write_idx;
    int queued_cnt;
    int rem_sectors;
    int mc_open_fd;
};

struct GtosLowSoundTail {
    struct SpuVoiceState voice_pool;
    unsigned char voice_pool_tail_gap[8];
    struct GtosSequencer sequencer;
    unsigned char sequencer_tail_gap[12];
};

struct GtosLowWestBody {
    struct GtosLowPrefix prefix;
    unsigned char autoload_timer;
    unsigned char autoload_result;
    unsigned char autoload_step;
    signed char autoload_display_state;
    struct GtosArcadeSeqState arcade_seq;
    int mc_slot_change_active;
    int root_screen_child;
    unsigned char root_transition_timer;
    unsigned char root_returning_flag;
    unsigned char menu_xa_bgm_active;
    unsigned char menu_xa_bgm_gap;
    struct GtosCarcadePreviewState carcade;
    int option_subpage_active;
    struct GtosSettingListState setting_list;
    struct GtosReplayListState replay_list;
    struct GtosPadConfigState pad_cfg;
    struct GtosCdRingState cd_ring;
    struct GtosLowSoundTail sound;
};

#ifdef VERSION_EU
struct GtosLowBssEu {
    unsigned char lead_gap[4];
    struct GtosLowWestBody body;
};
BSS_ASSERT(sizeof(struct GtosLowBssEu) == 0x1340);
BSS_ASSERT(BSS_OFFSETOF(struct GtosLowBssEu, body.sound) == 0x0c90);
static struct GtosLowBssEu s_gtos_low_bss;
#elif defined(VERSION_US)
struct GtosLowBssUs {
    unsigned char lead_gap[12];
    struct GtosLowWestBody body;
};
BSS_ASSERT(sizeof(struct GtosLowBssUs) == 0x1348);
BSS_ASSERT(BSS_OFFSETOF(struct GtosLowBssUs, body.sound) == 0x0c98);
static struct GtosLowBssUs s_gtos_low_bss;
#else
struct GtosLowBssJp {
    unsigned char lead_gap[12];
    struct GtosLowPrefix prefix;
    struct GtosArcadeSeqState arcade_seq;
    struct GtosCarcadePreviewState carcade;
    int root_screen_child;
    unsigned char root_transition_timer;
    unsigned char root_returning_flag;
    unsigned char menu_xa_bgm_active;
    unsigned char menu_xa_bgm_gap;
    int option_subpage_active;
    int mc_slot_change_active;
    struct GtosPadConfigState pad_cfg;
    struct GtosSettingListState setting_list;
    struct GtosReplayListState replay_list;
    int stream_dat_base_lba;
    struct GtosCdRingState cd_ring;
    struct GtosLowSoundTail sound;
};
BSS_ASSERT(sizeof(struct GtosLowBssJp) == 0x1348);
BSS_ASSERT(BSS_OFFSETOF(struct GtosLowBssJp, sound) == 0x0c98);
static struct GtosLowBssJp s_gtos_low_bss;
#endif

BSS_ASSERT(sizeof(struct GtosLowPrefix) == 0x910);
BSS_ASSERT(BSS_OFFSETOF(struct OtNode, cur) == 24);
BSS_ASSERT(BSS_OFFSETOF(struct InstBank, samples) == 28);
BSS_ASSERT(sizeof(struct GtosSequence) == 680);
BSS_ASSERT(sizeof(struct SpuVoiceState) == 968);
BSS_ASSERT(sizeof(struct GtosSequencer) == 724);
BSS_ASSERT(BSS_OFFSETOF(struct GtosSequencer, rate) == 4);
BSS_ASSERT(sizeof(struct GtosLowSoundTail) == 0x6b0);

asm(
#ifdef VERSION_US
    "\t.globl\tsound_node\nsound_node = s_gtos_low_bss + 0x000c\n"
    "\t.globl\tg_gtos_title_pad_state\ng_gtos_title_pad_state = s_gtos_low_bss + 0x001c\n"
    "\t.globl\tg_gtos_fade_ot_node\ng_gtos_fade_ot_node = s_gtos_low_bss + 0x006c\n"
    "\t.globl\tg_gtos_fade_ot_ptr\ng_gtos_fade_ot_ptr = s_gtos_low_bss + 0x0084\n"
    "\t.globl\tg_gtos_intro_dispenvs\ng_gtos_intro_dispenvs = s_gtos_low_bss + 0x008c\n"
    "\t.globl\tg_gtos_intro_disp_idx\ng_gtos_intro_disp_idx = s_gtos_low_bss + 0x00dc\n"
    "\t.globl\tg_gtos_intro_decode_idx\ng_gtos_intro_decode_idx = s_gtos_low_bss + 0x00de\n"
    "\t.globl\tg_gtos_intro_flip_pending\ng_gtos_intro_flip_pending = s_gtos_low_bss + 0x00e0\n"
    "\t.globl\tg_gtos_intro_vsync_ticks\ng_gtos_intro_vsync_ticks = s_gtos_low_bss + 0x00e2\n"
    "\t.globl\tg_gtos_sfx_inst_bank\ng_gtos_sfx_inst_bank = s_gtos_low_bss + 0x00e4\n"
    "\t.globl\tg_gtos_sfx_bank_pad_bss\ng_gtos_sfx_bank_pad_bss = s_gtos_low_bss + 0x0100\n"
    "\t.globl\tg_gtos_still_slice_buf\ng_gtos_still_slice_buf = s_gtos_low_bss + 0x08e4\n"
    "\t.globl\tg_gtos_still_slice_words\ng_gtos_still_slice_words = s_gtos_low_bss + 0x08e8\n"
    "\t.globl\tg_gtos_still_slices_remaining\ng_gtos_still_slices_remaining = s_gtos_low_bss + 0x08ec\n"
    "\t.globl\tg_gtos_still_upload_rect\ng_gtos_still_upload_rect = s_gtos_low_bss + 0x08f4\n"
    "\t.globl\tg_gtos_title_ot_node\ng_gtos_title_ot_node = s_gtos_low_bss + 0x08fc\n"
    "\t.globl\tg_gtos_autoload_timer_us\ng_gtos_autoload_timer_us = s_gtos_low_bss + 0x091c\n"
    "\t.globl\tg_gtos_autoload_result_us\ng_gtos_autoload_result_us = s_gtos_low_bss + 0x091d\n"
    "\t.globl\tg_gtos_autoload_step_us\ng_gtos_autoload_step_us = s_gtos_low_bss + 0x091e\n"
    "\t.globl\tg_gtos_autoload_display_state_us\ng_gtos_autoload_display_state_us = s_gtos_low_bss + 0x091f\n"
    "\t.globl\tg_gtos_arcade_seq_inst_bank\ng_gtos_arcade_seq_inst_bank = s_gtos_low_bss + 0x0920\n"
    "\t.globl\tg_gtos_arcade_bgm_sequence\ng_gtos_arcade_bgm_sequence = s_gtos_low_bss + 0x0928\n"
    "\t.globl\tg_gtos_arcade_seq_bank\ng_gtos_arcade_seq_bank = s_gtos_low_bss + 0x0bd0\n"
    "\t.globl\tg_gtos_arcade_seq_playing\ng_gtos_arcade_seq_playing = s_gtos_low_bss + 0x0bd4\n"
    "\t.globl\tg_gtmain_mc_slot_change_active\ng_gtmain_mc_slot_change_active = s_gtos_low_bss + 0x0bd8\n"
    "\t.globl\tg_gtos_root_child_screen_eu\ng_gtos_root_child_screen_eu = s_gtos_low_bss + 0x0bdc\n"
    "\t.globl\tg_gtos_root_screen_child\ng_gtos_root_screen_child = g_gtos_root_child_screen_eu\n"
    "\t.globl\tg_gtos_exit_fade_timer_eu\ng_gtos_exit_fade_timer_eu = s_gtos_low_bss + 0x0be0\n"
    "\t.globl\tg_gtos_root_transition_timer\ng_gtos_root_transition_timer = g_gtos_exit_fade_timer_eu\n"
    "\t.globl\tg_gtos_root_exiting_flag_eu\ng_gtos_root_exiting_flag_eu = s_gtos_low_bss + 0x0be1\n"
    "\t.globl\tg_gtos_root_returning_flag\ng_gtos_root_returning_flag = g_gtos_root_exiting_flag_eu\n"
    "\t.globl\tg_gtos_menu_xa_bgm_active\ng_gtos_menu_xa_bgm_active = s_gtos_low_bss + 0x0be2\n"
    "\t.globl\tg_gtos_menu_xa_bgm_active_eu\ng_gtos_menu_xa_bgm_active_eu = g_gtos_menu_xa_bgm_active\n"
    "\t.globl\tg_gtos_option_xa_active\ng_gtos_option_xa_active = g_gtos_menu_xa_bgm_active\n"
    "\t.globl\tg_gtos_carcade_index\ng_gtos_carcade_index = s_gtos_low_bss + 0x0be4\n"
    "\t.globl\tg_gtos_carcade_cd_file\ng_gtos_carcade_cd_file = s_gtos_low_bss + 0x0bec\n"
    "\t.globl\tg_gtos_carcade_stream_state_eu\ng_gtos_carcade_stream_state_eu = s_gtos_low_bss + 0x0c04\n"
    "\t.globl\tg_gtos_carcade_read_state\ng_gtos_carcade_read_state = g_gtos_carcade_stream_state_eu\n"
    "\t.globl\tg_gtos_carcade_base_lba\ng_gtos_carcade_base_lba = s_gtos_low_bss + 0x0c08\n"
    "\t.globl\tg_gtos_carcade_stream_slot_eu\ng_gtos_carcade_stream_slot_eu = s_gtos_low_bss + 0x0c0c\n"
    "\t.globl\tg_gtos_carcade_load_slot\ng_gtos_carcade_load_slot = g_gtos_carcade_stream_slot_eu\n"
    "\t.globl\tg_gtos_carcade_stream_substep_eu\ng_gtos_carcade_stream_substep_eu = s_gtos_low_bss + 0x0c0d\n"
    "\t.globl\tg_gtos_carcade_load_part\ng_gtos_carcade_load_part = g_gtos_carcade_stream_substep_eu\n"
    "\t.globl\tg_gtos_car_preview_selected\ng_gtos_car_preview_selected = s_gtos_low_bss + 0x0c0e\n"
    "\t.globl\tg_gtos_car_preview_ready\ng_gtos_car_preview_ready = s_gtos_low_bss + 0x0c10\n"
    "\t.globl\tg_gtos_car_preview_stage\ng_gtos_car_preview_stage = s_gtos_low_bss + 0x0c12\n"
    "\t.globl\tg_gtos_course_movie_disp_buf_eu\ng_gtos_course_movie_disp_buf_eu = s_gtos_low_bss + 0x0c14\n"
    "\t.globl\tg_gtos_preview_movie_disp_buf\ng_gtos_preview_movie_disp_buf = g_gtos_course_movie_disp_buf_eu\n"
    "\t.globl\tg_gtos_course_movie_dec_buf_us\ng_gtos_course_movie_dec_buf_us = s_gtos_low_bss + 0x0c18\n"
    "\t.globl\tg_gtos_course_movie_dec_buf_eu\ng_gtos_course_movie_dec_buf_eu = g_gtos_course_movie_dec_buf_us\n"
    "\t.globl\tg_gtos_arcade_exit_action\ng_gtos_arcade_exit_action = s_gtos_low_bss + 0x0c1c\n"
    "\t.globl\tg_gtos_arcade_xa_active\ng_gtos_arcade_xa_active = s_gtos_low_bss + 0x0c1d\n"
    "\t.globl\tg_gtos_carcade_bank_status\ng_gtos_carcade_bank_status = s_gtos_low_bss + 0x0c1e\n"
    "\t.globl\tg_gtos_mc_bg_tint_mode\ng_gtos_mc_bg_tint_mode = s_gtos_low_bss + 0x0c20\n"
    "\t.globl\tg_gtos_opt_subpage_edit_mode_us\ng_gtos_opt_subpage_edit_mode_us = s_gtos_low_bss + 0x0c24\n"
    "\t.globl\tg_gtos_option_subpage_active\ng_gtos_option_subpage_active = g_gtos_opt_subpage_edit_mode_us\n"
    "\t.globl\tg_gtos_setting_new_slot_idx_us\ng_gtos_setting_new_slot_idx_us = s_gtos_low_bss + 0x0c28\n"
    "\t.globl\tg_gtos_setting_data_ptr_us\ng_gtos_setting_data_ptr_us = s_gtos_low_bss + 0x0c2c\n"
    "\t.globl\tg_gtos_setting_records_ptr\ng_gtos_setting_records_ptr = g_gtos_setting_data_ptr_us\n"
    "\t.globl\tg_gtos_setting_list_entries_us\ng_gtos_setting_list_entries_us = s_gtos_low_bss + 0x0c30\n"
    "\t.globl\tg_gtos_setting_compat_flags_us\ng_gtos_setting_compat_flags_us = s_gtos_low_bss + 0x0c34\n"
    "\t.globl\tg_gtos_setting_list_ops_us\ng_gtos_setting_list_ops_us = s_gtos_low_bss + 0x0c38\n"
    "\t.globl\tg_gtos_setting_delete_mode_us\ng_gtos_setting_delete_mode_us = s_gtos_low_bss + 0x0c39\n"
    "\t.globl\tg_gtos_setting_delete_mode\ng_gtos_setting_delete_mode = g_gtos_setting_delete_mode_us\n"
    "\t.globl\tg_gtos_setting_pending_flag_us\ng_gtos_setting_pending_flag_us = s_gtos_low_bss + 0x0c3a\n"
    "\t.globl\tg_gtos_setting_delete_anim\ng_gtos_setting_delete_anim = g_gtos_setting_pending_flag_us\n"
    "\t.globl\tg_gtos_setting_name_buf\ng_gtos_setting_name_buf = s_gtos_low_bss + 0x0c40\n"
    "\t.globl\tg_gtos_opt_flags_or_replay_entries\ng_gtos_opt_flags_or_replay_entries = s_gtos_low_bss + 0x0c58\n"
    "\t.globl\tg_gtos_replay_list_items\ng_gtos_replay_list_items = g_gtos_opt_flags_or_replay_entries\n"
    "\t.globl\tg_gtos_replay_need_sectors\ng_gtos_replay_need_sectors = s_gtos_low_bss + 0x0c5c\n"
    "\t.globl\tg_gtos_replay_selected_blocks_eu\ng_gtos_replay_selected_blocks_eu = s_gtos_low_bss + 0x0c5e\n"
    "\t.globl\tg_gtos_replay_alloc_blocks\ng_gtos_replay_alloc_blocks = g_gtos_replay_selected_blocks_eu\n"
    "\t.globl\tg_gtmain_eu_mc_replay_max_blocks\ng_gtmain_eu_mc_replay_max_blocks = s_gtos_low_bss + 0x0c5f\n"
    "\t.globl\tg_gtos_replay_max_blocks\ng_gtos_replay_max_blocks = g_gtmain_eu_mc_replay_max_blocks\n"
    "\t.globl\tg_gtos_replay_has_new_slot_us\ng_gtos_replay_has_new_slot_us = s_gtos_low_bss + 0x0c60\n"
    "\t.globl\tg_gtos_replay_list_dirty\ng_gtos_replay_list_dirty = g_gtos_replay_has_new_slot_us\n"
    "\t.globl\tg_gtos_replay_delete_mode_us\ng_gtos_replay_delete_mode_us = s_gtos_low_bss + 0x0c61\n"
    "\t.globl\tg_gtos_replay_delete_chord\ng_gtos_replay_delete_chord = g_gtos_replay_delete_mode_us\n"
    "\t.globl\tg_gtos_replay_delete_tint_us\ng_gtos_replay_delete_tint_us = s_gtos_low_bss + 0x0c62\n"
    "\t.globl\tg_gtos_replay_delete_tint\ng_gtos_replay_delete_tint = g_gtos_replay_delete_tint_us\n"
    "\t.globl\tg_gtos_replay_delete_confirm_us\ng_gtos_replay_delete_confirm_us = s_gtos_low_bss + 0x0c63\n"
    "\t.globl\tg_gtos_replay_normal_mode\ng_gtos_replay_normal_mode = g_gtos_replay_delete_confirm_us\n"
    "\t.globl\tg_gtos_replay_dim_ineligible_us\ng_gtos_replay_dim_ineligible_us = s_gtos_low_bss + 0x0c64\n"
    "\t.globl\tg_gtos_replay_delete_filter\ng_gtos_replay_delete_filter = g_gtos_replay_dim_ineligible_us\n"
    "\t.globl\tg_gtos_replay_delete_anim_us\ng_gtos_replay_delete_anim_us = s_gtos_low_bss + 0x0c65\n"
    "\t.globl\tg_gtos_replay_delete_anim\ng_gtos_replay_delete_anim = g_gtos_replay_delete_anim_us\n"
    "\t.globl\tg_gtos_replay_selected_slot_us\ng_gtos_replay_selected_slot_us = s_gtos_low_bss + 0x0c66\n"
    "\t.globl\tg_gtos_replay_edit_slot\ng_gtos_replay_edit_slot = g_gtos_replay_selected_slot_us\n"
    "\t.globl\tg_gtos_fade_delay_timer_eu\ng_gtos_fade_delay_timer_eu = s_gtos_low_bss + 0x0c68\n"
    "\t.globl\tg_gtos_replay_exit_timer\ng_gtos_replay_exit_timer = g_gtos_fade_delay_timer_eu\n"
    "\t.globl\tclear_information_selection\nclear_information_selection = s_gtos_low_bss + 0x0c6c\n"
    "\t.globl\tclear_information_count\nclear_information_count = s_gtos_low_bss + 0x0c6d\n"
    "\t.globl\tg_gtos_pad_cfg_raw_bufs\ng_gtos_pad_cfg_raw_bufs = s_gtos_low_bss + 0x0c70\n"
    "\t.globl\tg_gtos_pad_cfg_dev_kind\ng_gtos_pad_cfg_dev_kind = s_gtos_low_bss + 0x0c78\n"
    "\t.globl\tg_gtos_pad_cfg_edit_focus\ng_gtos_pad_cfg_edit_focus = s_gtos_low_bss + 0x0c7a\n"
    "\t.globl\tg_gtos_negcon_calib_lo\ng_gtos_negcon_calib_lo = s_gtos_low_bss + 0x0c7b\n"
    "\t.globl\tg_gtos_negcon_calib_hi\ng_gtos_negcon_calib_hi = s_gtos_low_bss + 0x0c7c\n"
    "\t.globl\tg_gtos_cd_ring_ptrs\ng_gtos_cd_ring_ptrs = s_gtos_low_bss + 0x0c80\n"
    "\t.globl\tg_gtos_cd_ring_cur_dst\ng_gtos_cd_ring_cur_dst = s_gtos_low_bss + 0x0c84\n"
    "\t.globl\tg_gtos_cd_ring_write_idx\ng_gtos_cd_ring_write_idx = s_gtos_low_bss + 0x0c88\n"
    "\t.globl\tg_gtos_replay_menu_items_jp\ng_gtos_replay_menu_items_jp = s_gtos_low_bss + 0x0c8c\n"
    "\t.globl\tg_gtos_cd_ring_queued_cnt\ng_gtos_cd_ring_queued_cnt = g_gtos_replay_menu_items_jp\n"
    "\t.globl\tg_gtos_cd_ring_rem_sectors\ng_gtos_cd_ring_rem_sectors = s_gtos_low_bss + 0x0c90\n"
    "\t.globl\tg_gtos_mc_open_fd\ng_gtos_mc_open_fd = s_gtos_low_bss + 0x0c94\n"
    "\t.globl\tgtos_voice_pool\ngtos_voice_pool = s_gtos_low_bss + 0x0c98\n"
    "\t.globl\tg_gtos_voice_pool_pad_byte\ng_gtos_voice_pool_pad_byte = s_gtos_low_bss + 0x0c99\n"
    "\t.globl\tg_gtos_voice_pool_dirty_rev\ng_gtos_voice_pool_dirty_rev = s_gtos_low_bss + 0x0c9a\n"
    "\t.globl\tg_gtos_spu_voices\ng_gtos_spu_voices = s_gtos_low_bss + 0x0ca0\n"
    "\t.globl\tg_gtos_sequencer\ng_gtos_sequencer = s_gtos_low_bss + 0x1068\n"
    "\t.globl\tg_gtos_sequencer_rate\ng_gtos_sequencer_rate = s_gtos_low_bss + 0x106c\n"
#elif defined(VERSION_EU)
    "\t.globl\tsound_node\nsound_node = s_gtos_low_bss + 0x0004\n"
    "\t.globl\tg_gtos_title_pad_state\ng_gtos_title_pad_state = s_gtos_low_bss + 0x0014\n"
    "\t.globl\tg_gtos_fade_ot_node\ng_gtos_fade_ot_node = s_gtos_low_bss + 0x0064\n"
    "\t.globl\tg_gtos_fade_ot_ptr\ng_gtos_fade_ot_ptr = s_gtos_low_bss + 0x007c\n"
    "\t.globl\tg_gtos_intro_dispenvs\ng_gtos_intro_dispenvs = s_gtos_low_bss + 0x0084\n"
    "\t.globl\tg_gtos_intro_disp_idx\ng_gtos_intro_disp_idx = s_gtos_low_bss + 0x00d4\n"
    "\t.globl\tg_gtos_intro_decode_idx\ng_gtos_intro_decode_idx = s_gtos_low_bss + 0x00d6\n"
    "\t.globl\tg_gtos_intro_flip_pending\ng_gtos_intro_flip_pending = s_gtos_low_bss + 0x00d8\n"
    "\t.globl\tg_gtos_intro_vsync_ticks\ng_gtos_intro_vsync_ticks = s_gtos_low_bss + 0x00da\n"
    "\t.globl\tg_gtos_sfx_inst_bank\ng_gtos_sfx_inst_bank = s_gtos_low_bss + 0x00dc\n"
    "\t.globl\tg_gtos_sfx_bank_pad_bss\ng_gtos_sfx_bank_pad_bss = s_gtos_low_bss + 0x00f8\n"
    "\t.globl\tg_gtos_replay_menu_items_jp\ng_gtos_replay_menu_items_jp = s_gtos_low_bss + 0x0814\n"
    "\t.globl\tg_gtos_still_slice_buf\ng_gtos_still_slice_buf = s_gtos_low_bss + 0x08dc\n"
    "\t.globl\tg_gtos_still_slice_words\ng_gtos_still_slice_words = s_gtos_low_bss + 0x08e0\n"
    "\t.globl\tg_gtos_still_slices_remaining\ng_gtos_still_slices_remaining = s_gtos_low_bss + 0x08e4\n"
    "\t.globl\tg_gtos_still_upload_rect\ng_gtos_still_upload_rect = s_gtos_low_bss + 0x08ec\n"
    "\t.globl\tg_gtos_title_ot_node\ng_gtos_title_ot_node = s_gtos_low_bss + 0x08f4\n"
    "\t.globl\tg_gtos_autoload_timer_eu\ng_gtos_autoload_timer_eu = s_gtos_low_bss + 0x0914\n"
    "\t.globl\tg_gtos_autoload_result_eu\ng_gtos_autoload_result_eu = s_gtos_low_bss + 0x0915\n"
    "\t.globl\tg_gtos_autoload_step_eu\ng_gtos_autoload_step_eu = s_gtos_low_bss + 0x0916\n"
    "\t.globl\tg_gtos_autoload_display_state_eu\ng_gtos_autoload_display_state_eu = s_gtos_low_bss + 0x0917\n"
    "\t.globl\tg_gtos_arcade_seq_inst_bank\ng_gtos_arcade_seq_inst_bank = s_gtos_low_bss + 0x0918\n"
    "\t.globl\tg_gtos_arcade_bgm_sequence\ng_gtos_arcade_bgm_sequence = s_gtos_low_bss + 0x0920\n"
    "\t.globl\tg_gtos_arcade_seq_bank\ng_gtos_arcade_seq_bank = s_gtos_low_bss + 0x0bc8\n"
    "\t.globl\tg_gtos_arcade_seq_playing\ng_gtos_arcade_seq_playing = s_gtos_low_bss + 0x0bcc\n"
    "\t.globl\tg_gtos_mc_dirty_flag_eu\ng_gtos_mc_dirty_flag_eu = s_gtos_low_bss + 0x0bd0\n"
    "\t.globl\tg_gtmain_mc_slot_change_active\ng_gtmain_mc_slot_change_active = g_gtos_mc_dirty_flag_eu\n"
    "\t.globl\tg_gtos_root_child_screen_eu\ng_gtos_root_child_screen_eu = s_gtos_low_bss + 0x0bd4\n"
    "\t.globl\tg_gtos_root_screen_child\ng_gtos_root_screen_child = g_gtos_root_child_screen_eu\n"
    "\t.globl\tg_gtos_exit_fade_timer_eu\ng_gtos_exit_fade_timer_eu = s_gtos_low_bss + 0x0bd8\n"
    "\t.globl\tg_gtos_root_transition_timer\ng_gtos_root_transition_timer = g_gtos_exit_fade_timer_eu\n"
    "\t.globl\tg_gtos_root_exiting_flag_eu\ng_gtos_root_exiting_flag_eu = s_gtos_low_bss + 0x0bd9\n"
    "\t.globl\tg_gtos_root_returning_flag\ng_gtos_root_returning_flag = g_gtos_root_exiting_flag_eu\n"
    "\t.globl\tg_gtos_menu_xa_bgm_active\ng_gtos_menu_xa_bgm_active = s_gtos_low_bss + 0x0bda\n"
    "\t.globl\tg_gtos_menu_xa_bgm_active_eu\ng_gtos_menu_xa_bgm_active_eu = g_gtos_menu_xa_bgm_active\n"
    "\t.globl\tg_gtos_option_xa_active\ng_gtos_option_xa_active = g_gtos_menu_xa_bgm_active\n"
    "\t.globl\tg_gtos_carcade_index\ng_gtos_carcade_index = s_gtos_low_bss + 0x0bdc\n"
    "\t.globl\tg_gtos_carcade_cd_file\ng_gtos_carcade_cd_file = s_gtos_low_bss + 0x0be4\n"
    "\t.globl\tg_gtos_carcade_stream_state_eu\ng_gtos_carcade_stream_state_eu = s_gtos_low_bss + 0x0bfc\n"
    "\t.globl\tg_gtos_carcade_read_state\ng_gtos_carcade_read_state = g_gtos_carcade_stream_state_eu\n"
    "\t.globl\tg_gtos_carcade_base_lba\ng_gtos_carcade_base_lba = s_gtos_low_bss + 0x0c00\n"
    "\t.globl\tg_gtos_carcade_stream_slot_eu\ng_gtos_carcade_stream_slot_eu = s_gtos_low_bss + 0x0c04\n"
    "\t.globl\tg_gtos_carcade_load_slot\ng_gtos_carcade_load_slot = g_gtos_carcade_stream_slot_eu\n"
    "\t.globl\tg_gtos_carcade_stream_substep_eu\ng_gtos_carcade_stream_substep_eu = s_gtos_low_bss + 0x0c05\n"
    "\t.globl\tg_gtos_carcade_load_part\ng_gtos_carcade_load_part = g_gtos_carcade_stream_substep_eu\n"
    "\t.globl\tg_gtos_car_preview_selected\ng_gtos_car_preview_selected = s_gtos_low_bss + 0x0c06\n"
    "\t.globl\tg_gtos_car_preview_ready\ng_gtos_car_preview_ready = s_gtos_low_bss + 0x0c08\n"
    "\t.globl\tg_gtos_car_preview_stage\ng_gtos_car_preview_stage = s_gtos_low_bss + 0x0c0a\n"
    "\t.globl\tg_gtos_course_movie_disp_buf_eu\ng_gtos_course_movie_disp_buf_eu = s_gtos_low_bss + 0x0c0c\n"
    "\t.globl\tg_gtos_preview_movie_disp_buf\ng_gtos_preview_movie_disp_buf = g_gtos_course_movie_disp_buf_eu\n"
    "\t.globl\tg_gtos_course_movie_dec_buf_eu\ng_gtos_course_movie_dec_buf_eu = s_gtos_low_bss + 0x0c10\n"
    "\t.globl\tg_gtos_preview_movie_dec_buf\ng_gtos_preview_movie_dec_buf = g_gtos_course_movie_dec_buf_eu\n"
    "\t.globl\tg_gtos_arcade_exit_action\ng_gtos_arcade_exit_action = s_gtos_low_bss + 0x0c14\n"
    "\t.globl\tg_gtos_arcade_xa_active\ng_gtos_arcade_xa_active = s_gtos_low_bss + 0x0c15\n"
    "\t.globl\tg_gtos_carcade_bank_status\ng_gtos_carcade_bank_status = s_gtos_low_bss + 0x0c16\n"
    "\t.globl\tg_gtos_mc_bg_tint_mode\ng_gtos_mc_bg_tint_mode = s_gtos_low_bss + 0x0c18\n"
    "\t.globl\tg_gtos_opt_subpage_edit_mode_eu\ng_gtos_opt_subpage_edit_mode_eu = s_gtos_low_bss + 0x0c1c\n"
    "\t.globl\tg_gtos_option_subpage_active\ng_gtos_option_subpage_active = g_gtos_opt_subpage_edit_mode_eu\n"
    "\t.globl\tg_gtos_setting_new_slot_idx_eu\ng_gtos_setting_new_slot_idx_eu = s_gtos_low_bss + 0x0c20\n"
    "\t.globl\tg_gtos_setting_data_ptr_eu\ng_gtos_setting_data_ptr_eu = s_gtos_low_bss + 0x0c24\n"
    "\t.globl\tg_gtos_setting_records_ptr\ng_gtos_setting_records_ptr = g_gtos_setting_data_ptr_eu\n"
    "\t.globl\tg_gtos_setting_list_entries_eu\ng_gtos_setting_list_entries_eu = s_gtos_low_bss + 0x0c28\n"
    "\t.globl\tg_gtos_setting_compat_flags_eu\ng_gtos_setting_compat_flags_eu = s_gtos_low_bss + 0x0c2c\n"
    "\t.globl\tg_gtos_setting_list_ops_eu\ng_gtos_setting_list_ops_eu = s_gtos_low_bss + 0x0c30\n"
    "\t.globl\tg_gtos_setting_delete_mode_eu\ng_gtos_setting_delete_mode_eu = s_gtos_low_bss + 0x0c31\n"
    "\t.globl\tg_gtos_setting_delete_mode\ng_gtos_setting_delete_mode = g_gtos_setting_delete_mode_eu\n"
    "\t.globl\tg_gtos_setting_pending_flag_eu\ng_gtos_setting_pending_flag_eu = s_gtos_low_bss + 0x0c32\n"
    "\t.globl\tg_gtos_setting_delete_anim\ng_gtos_setting_delete_anim = g_gtos_setting_pending_flag_eu\n"
    "\t.globl\tg_gtos_setting_name_buf\ng_gtos_setting_name_buf = s_gtos_low_bss + 0x0c38\n"
    "\t.globl\tg_gtos_replay_list_entries_eu\ng_gtos_replay_list_entries_eu = s_gtos_low_bss + 0x0c50\n"
    "\t.globl\tg_gtos_replay_list_items\ng_gtos_replay_list_items = g_gtos_replay_list_entries_eu\n"
    "\t.globl\tg_gtos_replay_required_blocks_eu\ng_gtos_replay_required_blocks_eu = s_gtos_low_bss + 0x0c54\n"
    "\t.globl\tg_gtos_replay_need_sectors\ng_gtos_replay_need_sectors = g_gtos_replay_required_blocks_eu\n"
    "\t.globl\tg_gtos_replay_selected_blocks_eu\ng_gtos_replay_selected_blocks_eu = s_gtos_low_bss + 0x0c56\n"
    "\t.globl\tg_gtos_replay_alloc_blocks\ng_gtos_replay_alloc_blocks = g_gtos_replay_selected_blocks_eu\n"
    "\t.globl\tg_gtmain_eu_mc_replay_max_blocks\ng_gtmain_eu_mc_replay_max_blocks = s_gtos_low_bss + 0x0c57\n"
    "\t.globl\tg_gtos_replay_max_blocks\ng_gtos_replay_max_blocks = g_gtmain_eu_mc_replay_max_blocks\n"
    "\t.globl\tg_gtos_replay_has_new_slot_eu\ng_gtos_replay_has_new_slot_eu = s_gtos_low_bss + 0x0c58\n"
    "\t.globl\tg_gtos_replay_list_dirty\ng_gtos_replay_list_dirty = g_gtos_replay_has_new_slot_eu\n"
    "\t.globl\tg_gtos_replay_delete_mode_eu\ng_gtos_replay_delete_mode_eu = s_gtos_low_bss + 0x0c59\n"
    "\t.globl\tg_gtos_replay_delete_chord\ng_gtos_replay_delete_chord = g_gtos_replay_delete_mode_eu\n"
    "\t.globl\tg_gtos_replay_delete_tint_eu\ng_gtos_replay_delete_tint_eu = s_gtos_low_bss + 0x0c5a\n"
    "\t.globl\tg_gtos_replay_delete_tint\ng_gtos_replay_delete_tint = g_gtos_replay_delete_tint_eu\n"
    "\t.globl\tg_gtos_replay_delete_confirm_eu\ng_gtos_replay_delete_confirm_eu = s_gtos_low_bss + 0x0c5b\n"
    "\t.globl\tg_gtos_replay_normal_mode\ng_gtos_replay_normal_mode = g_gtos_replay_delete_confirm_eu\n"
    "\t.globl\tg_gtos_replay_dim_ineligible_eu\ng_gtos_replay_dim_ineligible_eu = s_gtos_low_bss + 0x0c5c\n"
    "\t.globl\tg_gtos_replay_delete_filter\ng_gtos_replay_delete_filter = g_gtos_replay_dim_ineligible_eu\n"
    "\t.globl\tg_gtos_replay_delete_anim_eu\ng_gtos_replay_delete_anim_eu = s_gtos_low_bss + 0x0c5d\n"
    "\t.globl\tg_gtos_replay_delete_anim\ng_gtos_replay_delete_anim = g_gtos_replay_delete_anim_eu\n"
    "\t.globl\tg_gtos_replay_selected_slot_eu\ng_gtos_replay_selected_slot_eu = s_gtos_low_bss + 0x0c5e\n"
    "\t.globl\tg_gtos_replay_edit_slot\ng_gtos_replay_edit_slot = g_gtos_replay_selected_slot_eu\n"
    "\t.globl\tg_gtos_fade_delay_timer_eu\ng_gtos_fade_delay_timer_eu = s_gtos_low_bss + 0x0c60\n"
    "\t.globl\tg_gtos_replay_exit_timer\ng_gtos_replay_exit_timer = g_gtos_fade_delay_timer_eu\n"
    "\t.globl\tclear_information_selection\nclear_information_selection = s_gtos_low_bss + 0x0c64\n"
    "\t.globl\tclear_information_count\nclear_information_count = s_gtos_low_bss + 0x0c65\n"
    "\t.globl\tg_gtos_pad_cfg_raw_bufs\ng_gtos_pad_cfg_raw_bufs = s_gtos_low_bss + 0x0c68\n"
    "\t.globl\tg_gtos_pad_cfg_dev_kind\ng_gtos_pad_cfg_dev_kind = s_gtos_low_bss + 0x0c70\n"
    "\t.globl\tg_gtos_pad_cfg_edit_focus\ng_gtos_pad_cfg_edit_focus = s_gtos_low_bss + 0x0c72\n"
    "\t.globl\tg_gtos_negcon_calib_lo\ng_gtos_negcon_calib_lo = s_gtos_low_bss + 0x0c73\n"
    "\t.globl\tg_gtos_negcon_calib_hi\ng_gtos_negcon_calib_hi = s_gtos_low_bss + 0x0c74\n"
    "\t.globl\tg_gtos_cd_ring_ptrs\ng_gtos_cd_ring_ptrs = s_gtos_low_bss + 0x0c78\n"
    "\t.globl\tg_gtos_cd_ring_cur_dst\ng_gtos_cd_ring_cur_dst = s_gtos_low_bss + 0x0c7c\n"
    "\t.globl\tg_gtos_cd_ring_write_idx\ng_gtos_cd_ring_write_idx = s_gtos_low_bss + 0x0c80\n"
    "\t.globl\tg_gtos_cd_ring_queued_cnt\ng_gtos_cd_ring_queued_cnt = s_gtos_low_bss + 0x0c84\n"
    "\t.globl\tg_gtos_cd_ring_rem_sectors\ng_gtos_cd_ring_rem_sectors = s_gtos_low_bss + 0x0c88\n"
    "\t.globl\tg_gtos_mc_open_fd\ng_gtos_mc_open_fd = s_gtos_low_bss + 0x0c8c\n"
    "\t.globl\tgtos_voice_pool\ngtos_voice_pool = s_gtos_low_bss + 0x0c90\n"
    "\t.globl\tg_gtos_voice_pool_pad_byte\ng_gtos_voice_pool_pad_byte = s_gtos_low_bss + 0x0c91\n"
    "\t.globl\tg_gtos_voice_pool_dirty_rev\ng_gtos_voice_pool_dirty_rev = s_gtos_low_bss + 0x0c92\n"
    "\t.globl\tg_gtos_spu_voices\ng_gtos_spu_voices = s_gtos_low_bss + 0x0c98\n"
    "\t.globl\tg_gtos_sequencer\ng_gtos_sequencer = s_gtos_low_bss + 0x1060\n"
    "\t.globl\tg_gtos_sequencer_rate\ng_gtos_sequencer_rate = s_gtos_low_bss + 0x1064\n"
#else
    "\t.globl\tsound_node\nsound_node = s_gtos_low_bss + 0x000c\n"
    "\t.globl\tg_gtos_title_pad_state\ng_gtos_title_pad_state = s_gtos_low_bss + 0x001c\n"
    "\t.globl\tg_gtos_fade_ot_node\ng_gtos_fade_ot_node = s_gtos_low_bss + 0x006c\n"
    "\t.globl\tg_gtos_fade_ot_ptr\ng_gtos_fade_ot_ptr = s_gtos_low_bss + 0x0084\n"
    "\t.globl\tg_gtos_intro_dispenvs\ng_gtos_intro_dispenvs = s_gtos_low_bss + 0x008c\n"
    "\t.globl\tg_gtos_intro_disp_idx\ng_gtos_intro_disp_idx = s_gtos_low_bss + 0x00dc\n"
    "\t.globl\tg_gtos_intro_decode_idx\ng_gtos_intro_decode_idx = s_gtos_low_bss + 0x00de\n"
    "\t.globl\tg_gtos_intro_flip_pending\ng_gtos_intro_flip_pending = s_gtos_low_bss + 0x00e0\n"
    "\t.globl\tg_gtos_intro_vsync_ticks\ng_gtos_intro_vsync_ticks = s_gtos_low_bss + 0x00e2\n"
    "\t.globl\tg_gtos_sfx_inst_bank\ng_gtos_sfx_inst_bank = s_gtos_low_bss + 0x00e4\n"
    "\t.globl\tg_gtos_sfx_bank_pad_bss\ng_gtos_sfx_bank_pad_bss = s_gtos_low_bss + 0x0100\n"
    "\t.globl\tg_gtos_still_slice_buf\ng_gtos_still_slice_buf = s_gtos_low_bss + 0x08e4\n"
    "\t.globl\tg_gtos_still_slice_words\ng_gtos_still_slice_words = s_gtos_low_bss + 0x08e8\n"
    "\t.globl\tg_gtos_still_slices_remaining\ng_gtos_still_slices_remaining = s_gtos_low_bss + 0x08ec\n"
    "\t.globl\tg_gtos_still_upload_rect\ng_gtos_still_upload_rect = s_gtos_low_bss + 0x08f4\n"
    "\t.globl\tg_gtos_title_ot_node\ng_gtos_title_ot_node = s_gtos_low_bss + 0x08fc\n"
    "\t.globl\tg_gtos_arcade_seq_inst_bank\ng_gtos_arcade_seq_inst_bank = s_gtos_low_bss + 0x091c\n"
    "\t.globl\tg_gtos_arcade_bgm_sequence\ng_gtos_arcade_bgm_sequence = s_gtos_low_bss + 0x0924\n"
    "\t.globl\tg_gtos_arcade_seq_bank\ng_gtos_arcade_seq_bank = s_gtos_low_bss + 0x0bcc\n"
    "\t.globl\tg_gtos_arcade_seq_playing\ng_gtos_arcade_seq_playing = s_gtos_low_bss + 0x0bd0\n"
    "\t.globl\tg_gtos_carcade_index\ng_gtos_carcade_index = s_gtos_low_bss + 0x0bd4\n"
    "\t.globl\tg_gtos_carcade_cd_file\ng_gtos_carcade_cd_file = s_gtos_low_bss + 0x0bdc\n"
    "\t.globl\tg_gtos_carcade_stream_state_eu\ng_gtos_carcade_stream_state_eu = s_gtos_low_bss + 0x0bf4\n"
    "\t.globl\tg_gtos_carcade_read_state\ng_gtos_carcade_read_state = g_gtos_carcade_stream_state_eu\n"
    "\t.globl\tg_gtos_carcade_base_lba\ng_gtos_carcade_base_lba = s_gtos_low_bss + 0x0bf8\n"
    "\t.globl\tg_gtos_carcade_stream_slot_eu\ng_gtos_carcade_stream_slot_eu = s_gtos_low_bss + 0x0bfc\n"
    "\t.globl\tg_gtos_carcade_load_slot\ng_gtos_carcade_load_slot = g_gtos_carcade_stream_slot_eu\n"
    "\t.globl\tg_gtos_carcade_stream_substep_eu\ng_gtos_carcade_stream_substep_eu = s_gtos_low_bss + 0x0bfd\n"
    "\t.globl\tg_gtos_carcade_load_part\ng_gtos_carcade_load_part = g_gtos_carcade_stream_substep_eu\n"
    "\t.globl\tg_gtos_car_preview_selected\ng_gtos_car_preview_selected = s_gtos_low_bss + 0x0bfe\n"
    "\t.globl\tg_gtos_car_preview_ready\ng_gtos_car_preview_ready = s_gtos_low_bss + 0x0c00\n"
    "\t.globl\tg_gtos_car_preview_stage\ng_gtos_car_preview_stage = s_gtos_low_bss + 0x0c02\n"
    "\t.globl\tg_gtos_course_movie_disp_buf_eu\ng_gtos_course_movie_disp_buf_eu = s_gtos_low_bss + 0x0c04\n"
    "\t.globl\tg_gtos_preview_movie_disp_buf\ng_gtos_preview_movie_disp_buf = g_gtos_course_movie_disp_buf_eu\n"
    "\t.globl\tg_gtos_course_movie_dec_buf_eu\ng_gtos_course_movie_dec_buf_eu = s_gtos_low_bss + 0x0c08\n"
    "\t.globl\tg_gtos_preview_movie_dec_buf\ng_gtos_preview_movie_dec_buf = g_gtos_course_movie_dec_buf_eu\n"
    "\t.globl\tg_gtos_arcade_exit_action\ng_gtos_arcade_exit_action = s_gtos_low_bss + 0x0c0c\n"
    "\t.globl\tg_gtos_arcade_xa_active\ng_gtos_arcade_xa_active = s_gtos_low_bss + 0x0c0d\n"
    "\t.globl\tg_gtos_carcade_bank_status\ng_gtos_carcade_bank_status = s_gtos_low_bss + 0x0c0e\n"
    "\t.globl\tg_gtos_mc_bg_tint_mode\ng_gtos_mc_bg_tint_mode = s_gtos_low_bss + 0x0c10\n"
    "\t.globl\tg_gtos_root_child_screen_eu\ng_gtos_root_child_screen_eu = s_gtos_low_bss + 0x0c14\n"
    "\t.globl\tg_gtos_root_screen_child\ng_gtos_root_screen_child = g_gtos_root_child_screen_eu\n"
    "\t.globl\tg_gtos_exit_fade_timer_eu\ng_gtos_exit_fade_timer_eu = s_gtos_low_bss + 0x0c18\n"
    "\t.globl\tg_gtos_root_transition_timer\ng_gtos_root_transition_timer = g_gtos_exit_fade_timer_eu\n"
    "\t.globl\tg_gtos_root_exiting_flag_eu\ng_gtos_root_exiting_flag_eu = s_gtos_low_bss + 0x0c19\n"
    "\t.globl\tg_gtos_root_returning_flag\ng_gtos_root_returning_flag = g_gtos_root_exiting_flag_eu\n"
    "\t.globl\tg_gtos_menu_xa_bgm_active\ng_gtos_menu_xa_bgm_active = s_gtos_low_bss + 0x0c1a\n"
    "\t.globl\tg_gtos_menu_xa_bgm_active_eu\ng_gtos_menu_xa_bgm_active_eu = g_gtos_menu_xa_bgm_active\n"
    "\t.globl\tg_gtos_option_xa_active\ng_gtos_option_xa_active = g_gtos_menu_xa_bgm_active\n"
    "\t.globl\tg_gtos_option_subpage_active\ng_gtos_option_subpage_active = s_gtos_low_bss + 0x0c1c\n"
    "\t.globl\tg_gtmain_mc_slot_change_active\ng_gtmain_mc_slot_change_active = s_gtos_low_bss + 0x0c20\n"
    "\t.globl\tclear_information_selection\nclear_information_selection = s_gtos_low_bss + 0x0c24\n"
    "\t.globl\tclear_information_count\nclear_information_count = s_gtos_low_bss + 0x0c25\n"
    "\t.globl\tg_gtos_pad_cfg_raw_bufs\ng_gtos_pad_cfg_raw_bufs = s_gtos_low_bss + 0x0c28\n"
    "\t.globl\tg_gtos_pad_cfg_dev_kind\ng_gtos_pad_cfg_dev_kind = s_gtos_low_bss + 0x0c30\n"
    "\t.globl\tg_gtos_pad_cfg_edit_focus\ng_gtos_pad_cfg_edit_focus = s_gtos_low_bss + 0x0c32\n"
    "\t.globl\tg_gtos_negcon_calib_lo\ng_gtos_negcon_calib_lo = s_gtos_low_bss + 0x0c33\n"
    "\t.globl\tg_gtos_negcon_calib_hi\ng_gtos_negcon_calib_hi = s_gtos_low_bss + 0x0c34\n"
    "\t.globl\tg_gtos_setting_new_slot_idx\ng_gtos_setting_new_slot_idx = s_gtos_low_bss + 0x0c38\n"
    "\t.globl\tg_gtos_setting_records_ptr\ng_gtos_setting_records_ptr = s_gtos_low_bss + 0x0c3c\n"
    "\t.globl\tg_gtos_setting_menu_entries\ng_gtos_setting_menu_entries = s_gtos_low_bss + 0x0c40\n"
    "\t.globl\tg_gtos_setting_entry_flags\ng_gtos_setting_entry_flags = s_gtos_low_bss + 0x0c44\n"
    "\t.globl\tg_gtos_setting_ui_flags\ng_gtos_setting_ui_flags = s_gtos_low_bss + 0x0c48\n"
    "\t.globl\tg_gtos_setting_delete_mode\ng_gtos_setting_delete_mode = s_gtos_low_bss + 0x0c49\n"
    "\t.globl\tg_gtos_setting_delete_anim\ng_gtos_setting_delete_anim = s_gtos_low_bss + 0x0c4a\n"
    "\t.globl\tg_gtos_setting_name_buf\ng_gtos_setting_name_buf = s_gtos_low_bss + 0x0c50\n"
    "\t.globl\tg_gtos_replay_list_items\ng_gtos_replay_list_items = s_gtos_low_bss + 0x0c68\n"
    "\t.globl\tg_gtos_replay_need_sectors\ng_gtos_replay_need_sectors = s_gtos_low_bss + 0x0c6c\n"
    "\t.globl\tg_gtos_replay_alloc_blocks\ng_gtos_replay_alloc_blocks = s_gtos_low_bss + 0x0c6e\n"
    "\t.globl\tg_gtos_replay_max_blocks\ng_gtos_replay_max_blocks = s_gtos_low_bss + 0x0c6f\n"
    "\t.globl\tg_gtos_replay_list_dirty\ng_gtos_replay_list_dirty = s_gtos_low_bss + 0x0c70\n"
    "\t.globl\tg_gtos_replay_delete_chord\ng_gtos_replay_delete_chord = s_gtos_low_bss + 0x0c71\n"
    "\t.globl\tg_gtos_replay_delete_tint\ng_gtos_replay_delete_tint = s_gtos_low_bss + 0x0c72\n"
    "\t.globl\tg_gtos_replay_normal_mode\ng_gtos_replay_normal_mode = s_gtos_low_bss + 0x0c73\n"
    "\t.globl\tg_gtos_replay_delete_filter\ng_gtos_replay_delete_filter = s_gtos_low_bss + 0x0c74\n"
    "\t.globl\tg_gtos_replay_delete_anim\ng_gtos_replay_delete_anim = s_gtos_low_bss + 0x0c75\n"
    "\t.globl\tg_gtos_replay_edit_slot\ng_gtos_replay_edit_slot = s_gtos_low_bss + 0x0c76\n"
    "\t.globl\tg_gtos_fade_delay_timer_eu\ng_gtos_fade_delay_timer_eu = s_gtos_low_bss + 0x0c78\n"
    "\t.globl\tg_gtos_replay_exit_timer\ng_gtos_replay_exit_timer = g_gtos_fade_delay_timer_eu\n"
    "\t.globl\tg_gtos_stream_dat_base_lba\ng_gtos_stream_dat_base_lba = s_gtos_low_bss + 0x0c7c\n"
    "\t.globl\tg_gtos_cd_ring_ptrs\ng_gtos_cd_ring_ptrs = s_gtos_low_bss + 0x0c80\n"
    "\t.globl\tg_gtos_cd_ring_cur_dst\ng_gtos_cd_ring_cur_dst = s_gtos_low_bss + 0x0c84\n"
    "\t.globl\tg_gtos_cd_ring_write_idx\ng_gtos_cd_ring_write_idx = s_gtos_low_bss + 0x0c88\n"
    "\t.globl\tg_gtos_cd_ring_queued_cnt\ng_gtos_cd_ring_queued_cnt = s_gtos_low_bss + 0x0c8c\n"
    "\t.globl\tg_gtos_cd_ring_rem_sectors\ng_gtos_cd_ring_rem_sectors = s_gtos_low_bss + 0x0c90\n"
    "\t.globl\tg_gtos_mc_open_fd\ng_gtos_mc_open_fd = s_gtos_low_bss + 0x0c94\n"
    "\t.globl\tgtos_voice_pool\ngtos_voice_pool = s_gtos_low_bss + 0x0c98\n"
    "\t.globl\tg_gtos_voice_pool_pad_byte\ng_gtos_voice_pool_pad_byte = s_gtos_low_bss + 0x0c99\n"
    "\t.globl\tg_gtos_voice_pool_dirty_rev\ng_gtos_voice_pool_dirty_rev = s_gtos_low_bss + 0x0c9a\n"
    "\t.globl\tg_gtos_spu_voices\ng_gtos_spu_voices = s_gtos_low_bss + 0x0ca0\n"
    "\t.globl\tg_gtos_sequencer\ng_gtos_sequencer = s_gtos_low_bss + 0x1068\n"
    "\t.globl\tg_gtos_sequencer_rate\ng_gtos_sequencer_rate = s_gtos_low_bss + 0x106c\n"
#endif
);
