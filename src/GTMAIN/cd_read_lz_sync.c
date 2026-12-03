#include "gtmain_internal.h"

extern unsigned char g_gtmain_xa_track_finished_flag;
void common_cd_set_sector_cb(void (*)(void)) __asm__("cd_set_sector_cb");
void common_cd_read_start(unsigned int) __asm__("cd_read_from_sector");
int common_cd_wait_sector(void) __asm__("cd_lz_next_sector");
void common_cd_read_wait(void) __asm__("cd_read_wait");
void common_cd_sector_cb(void) __asm__("cd_lz_sector_cb");
#include "common_cd_read_lz_stream.inl"
#include "gt_crt.h"

int cd_read_lz_sync(unsigned char *dst, unsigned int offset, unsigned int src_len, unsigned int out_len)
{
    return common_cd_read_lz_stream_body(
        &g_gtmain_xa_track_finished_flag,
        &errno,
        &g_gtmain_cd_stream_ring_ptrs,
        &g_gtmain_cd_stream_cur_dst,
        &g_gtmain_cd_stream_ring_idx,
        &g_gtmain_cd_stream_buffered_cnt,
        &g_gtmain_cd_stream_rem_sectors,
        dst, offset, src_len, out_len);
}
