/* Boot pad, splash ordering-table, and primary GPU primitive buffer storage. */
#include "bss_layout.h"
#include "player_pad.h"

BSS_ASSERT(sizeof(PadState) == 74);

/* Strong .bss layout (0x70 bytes):
 *   +0x00: g_boot_pad_input_state (74 B PadState + 6 B alignment to +0x50)
 *   +0x50: g_boot_splash_ot_node  (16 B queue node + 8 B trailing gap to +0x68)
 *   +0x68: g_boot_splash_ot_cur   (4 B int + 4 B trailing gap to +0x70) */
static PadState g_boot_pad_input_state;
static unsigned int g_boot_splash_ot_node[4];
static unsigned char s_boot_splash_ot_node_gap[8];
static int g_boot_splash_ot_cur;
static unsigned char s_boot_splash_ot_cur_gap[4];

BSS_ASSERT(sizeof(g_boot_splash_ot_node) == 16);

asm("\t.globl\tg_boot_pad_input_state\n"
    "\t.globl\tg_boot_splash_ot_node\n"
    "\t.globl\tg_boot_splash_ot_cur\n");

/* Primary 32 KiB GPU primitive buffer. */
char g_boot_prim_buf_0[0x8000];
