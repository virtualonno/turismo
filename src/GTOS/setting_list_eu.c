#ifdef VERSION_EU
#define SL_MENU               g_gtos_setting_list_menu_eu
#define SL_NEW_SLOT_IDX       g_gtos_setting_new_slot_idx_eu
#define SL_DATA_PTR           g_gtos_setting_data_ptr_eu
#define SL_ENTRIES            g_gtos_setting_list_entries_eu
#define SL_COMPAT_FLAGS       g_gtos_setting_compat_flags_eu
#define SL_OPS                g_gtos_setting_list_ops_eu
#define SL_DELETE_MODE        g_gtos_setting_delete_mode_eu
#define SL_PENDING_FLAG       g_gtos_setting_pending_flag_eu
#define SL_LOAD_BUILD         setting_load_list_build_eu
#define SL_LOAD_INPUT         setting_load_list_input_eu
#define SL_DRAW               mc_setting_list_draw_eu
#define SL_SAVE_BUILD         setting_save_list_build_eu
#define SL_SAVE_INPUT         setting_save_list_input_eu

#include "setting_list_west.h"

asm("\t.globl\tsetting_save_list_input\nsetting_save_list_input = setting_save_list_input_eu\n");
#endif
