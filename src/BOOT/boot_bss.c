/* Boot pad, splash ordering-table, and primary GPU primitive buffer storage. */
#include "bss_layout.h"
#include "ordering_table.h"
#include "player_pad.h"

BSS_ASSERT(sizeof(PadState) == 74);
BSS_ASSERT(sizeof(struct OtNode) == 28);

/* Strong .bss layout (0x70 bytes):
 *   +0x00: g_boot_pad_input_state (74 B PadState + 6 B alignment to +0x50)
 *   +0x50: g_boot_splash_ot_node  (28 B struct OtNode; .cur lies at +0x18 = +0x68,
 *                                  plus 4 B trailing gap to +0x70) */
static PadState g_boot_pad_input_state;
static struct OtNode g_boot_splash_ot_node;
static unsigned char s_boot_splash_ot_cur_gap[4];

asm("\t.globl\tg_boot_pad_input_state\n"
    "\t.globl\tg_boot_splash_ot_node\n"
    "\t.globl\tg_boot_splash_ot_cur\n"
    "g_boot_splash_ot_cur = g_boot_splash_ot_node + 0x18\n");

/* Primary 32 KiB GPU primitive buffer. */
char g_boot_prim_buf_0[0x8000];
