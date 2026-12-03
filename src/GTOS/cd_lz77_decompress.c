#include "gtos_internal.h"

void common_cd_set_sector_cb(void (*)(void)) __asm__("cd_set_sector_cb_gtos");
void common_cd_read_start(unsigned int) __asm__("cd_read_begin_lba");
int common_cd_wait_sector(void) __asm__("cd_lz77_wait_sector");
void common_cd_read_wait(void) __asm__("cd_read_wait");
void common_cd_sector_cb(void) __asm__("cd_lz77_sector_cb");
#include "common_cd_read_lz_stream.inl"

int cd_lz77_decompress(unsigned char *dst, unsigned int offset, unsigned int src_len, unsigned int out_len)
{
    return common_cd_read_lz_stream_body(
        &g_gtos_cd_read_error_flag,
        &g_crt_cwd_buf,
        &g_gtos_cd_ring_ptrs,
        &g_gtos_cd_ring_cur_dst,
        &g_gtos_cd_ring_write_idx,
        &g_gtos_cd_ring_queued_cnt,
        &g_gtos_cd_ring_rem_sectors,
        dst, offset, src_len, out_len);
}
