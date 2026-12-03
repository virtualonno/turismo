#include "gtend_internal.h"

void common_cd_set_sector_cb(void (*)(void)) __asm__("cd_read_set_sector_cb");
void common_cd_read_start(unsigned int) __asm__("cd_read_start");
int common_cd_wait_sector(void) __asm__("lzss_ring_next_sector");
void common_cd_read_wait(void) __asm__("cd_read_wait");
void common_cd_sector_cb(void) __asm__("lzss_ring_sector_cb");
#include "common_cd_read_lz_stream.inl"
#include "gt_crt.h"

int cd_lzss_decompress(unsigned char *dst, unsigned int offset, unsigned int src_len, unsigned int out_len)
{
    return common_cd_read_lz_stream_body(
        &g_gtend_cd_transfer_done,
        &errno,
        &g_gtend_cd_ring_ptrs,
        &g_gtend_cd_ring_write_ptr,
        &g_gtend_cd_ring_write_idx,
        &g_gtend_cd_ring_ready_count,
        &g_gtend_cd_ring_sectors_left,
        dst, offset, src_len, out_len);
}
