/* Replay mode header pointer table and atan2 octant sign/angle tables. */

extern const char g_gtmain_mode_hdr_gt[16];
extern const char g_gtmain_mode_hdr_arcade[8];
extern const char g_gtmain_mode_s_4[8];
extern const char g_gtmain_mode_s_3[16];
extern const char g_gtmain_mode_s_2[12];
extern const char g_gtmain_mode_s_1[12];
extern const char g_gtmain_mode_s_0[12];

static const char *k_gtmain_replay_header_ptrs[9] = {
    g_gtmain_mode_hdr_arcade,
    g_gtmain_mode_hdr_arcade,
    g_gtmain_mode_hdr_gt,
    g_gtmain_mode_s_0,
    g_gtmain_mode_s_1,
    g_gtmain_mode_s_2,
    g_gtmain_mode_s_3,
    g_gtmain_mode_s_4,
    g_gtmain_mode_s_3,
};
asm("\t.globl\tk_gtmain_replay_event_type_ptrs\nk_gtmain_replay_event_type_ptrs = k_gtmain_replay_header_ptrs + 12\n");

void *k_gtmain_exec_stack_top = (void *)0x801fff00u;

#include "trig_atan2_octants.inc"
