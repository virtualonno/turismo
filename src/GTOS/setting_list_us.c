#ifdef VERSION_US
#define SL_MENU               g_gtos_setting_list_menu_us
#define SL_NEW_SLOT_IDX       g_gtos_setting_new_slot_idx_us
#define SL_DATA_PTR           g_gtos_setting_data_ptr_us
#define SL_ENTRIES            g_gtos_setting_list_entries_us
#define SL_COMPAT_FLAGS       g_gtos_setting_compat_flags_us
#define SL_OPS                g_gtos_setting_list_ops_us
#define SL_DELETE_MODE        g_gtos_setting_delete_mode_us
#define SL_PENDING_FLAG       g_gtos_setting_pending_flag_us
#define SL_LOAD_BUILD         setting_load_list_build_us
#define SL_LOAD_INPUT         setting_load_list_input_us
#define SL_DRAW               mc_setting_list_draw_us
#define SL_SAVE_BUILD         setting_save_list_build_us
#define SL_SAVE_INPUT         setting_save_list_input_us

#include "setting_list_west.h"

asm("\t.globl\tsetting_save_list_input\nsetting_save_list_input = setting_save_list_input_us\n");
#endif
