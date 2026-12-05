/* CD streaming ring state .bss variables (4-byte aligned scalars). */

#if !defined(VERSION_US) && !defined(VERSION_EU)
static int g_gtend_stream_dat_lba;
#endif
static unsigned char **g_cd_ring_ptrs;
static unsigned char *g_cd_ring_cur_dst;
static int g_cd_ring_write_idx;
static int g_cd_ring_queued_cnt;
static int g_cd_ring_rem_sectors;

asm(
#if !defined(VERSION_US) && !defined(VERSION_EU)
    "\t.globl\tg_gtend_stream_dat_lba\n"
#endif
    "\t.globl\tg_cd_ring_ptrs\n"
    "\t.globl\tg_cd_ring_cur_dst\n"
    "\t.globl\tg_cd_ring_write_idx\n"
    "\t.globl\tg_cd_ring_queued_cnt\n"
    "\t.globl\tg_cd_ring_rem_sectors\n");
