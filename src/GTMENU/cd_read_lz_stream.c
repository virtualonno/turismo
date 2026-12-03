#include "gtmenu_internal.h"

extern unsigned char g_gtmenu_cd_read_abort_flag;
void common_cd_set_sector_cb(void (*)(void)) __asm__("cd_read_set_sector_cb");
void common_cd_read_start(unsigned int) __asm__("cd_read_start_sector");
int common_cd_wait_sector(void) __asm__("cd_lz_wait_sector");
void common_cd_read_wait(void) __asm__("cd_wait_read_done");
void common_cd_sector_cb(void) __asm__("cd_lz_sector_cb");
#include "common_cd_read_lz_stream.inl"
#include "gt_crt.h"

int cd_read_lz_stream(unsigned char *dst, unsigned int offset, unsigned int src_len, unsigned int out_len)
{
    return common_cd_read_lz_stream_body(
        &g_gtmenu_cd_read_abort_flag,
        &errno,
        &g_gtmenu_cd_ring_sector_ptrs,
        &g_gtmenu_cd_ring_cur_dst,
        &g_gtmenu_cd_ring_slot_idx,
        &g_gtmenu_cd_ring_buffered_count,
        &g_gtmenu_cd_ring_sectors_left,
        dst, offset, src_len, out_len);
}
