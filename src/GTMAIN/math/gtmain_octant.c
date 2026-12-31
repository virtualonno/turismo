/* Replay mode header pointer table and atan2 octant sign/angle tables. */

#include "math/math_decls.h"
#include "font/font_decls.h"
#include "hw/psx_hw.h"

static const char *k_gtmain_replay_header_ptrs[3] = {
    g_gtmain_mode_hdr_arcade,
    g_gtmain_mode_hdr_arcade,
    g_gtmain_mode_hdr_gt,
};
const char *k_gtmain_replay_event_type_ptrs[6] = {
    g_gtmain_mode_s_0,
    g_gtmain_mode_s_1,
    g_gtmain_mode_s_2,
    g_gtmain_mode_s_3,
    g_gtmain_mode_s_4,
    g_gtmain_mode_s_3,
};

void *k_gtmain_exec_stack_top = (void *)PSX_RAM_STACK_TOP;

#include "math/trig_atan2_octants.inc"
