#include "gt_crt.h"
#include "gtmain_internal.h"

extern int g_gtmain_save_data_checksum;

static int store_save_game_data(int dst_buf)
{
    int src;

    src = (int)g_gtmain_save_data_buf;
    g_gtmain_save_data_checksum = compute_edc_checksum(src, 0x6ba4);
    crt_memcpy(dst_buf, src, 0x6ba8);
    return 0x6ba8;
}
asm("\t.globl\tgame_data_pack\ngame_data_pack = store_save_game_data\n");
