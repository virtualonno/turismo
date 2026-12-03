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

#define RLB_FUNC             replay_list_build_eu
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

asm("\t.globl\treplay_list_build\nreplay_list_build = replay_list_build_eu\n");
#endif
