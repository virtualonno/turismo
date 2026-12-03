#include "gt_crt.h"
#include "gtmain_internal.h"
#include "game_mode.h"


void save_replay_buffer(char *dst)
{
    char *src = g_gtmain_replay_primary_buf;
    int n = replay_block_byte_size(src);
    crt_memcpy(dst, src, n);
    if (g_gtmain_replay_primary_event_kind == GAME_MODE_2P_BATTLE) {
        int n2 = replay_block_byte_size(g_gtmain_replay_primary_buf + 9044);
        crt_memcpy(dst + n, g_gtmain_replay_primary_buf + 9044, n2);
    }
}
