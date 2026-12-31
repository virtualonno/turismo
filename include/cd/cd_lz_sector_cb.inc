int cd_lz_sector_cb(void)
{
    int idx;
    int cnt;
    int rem;
    unsigned char **ptrs;

    CdGetSector(g_cd_ring_cur_dst, 512);
    idx = g_cd_ring_write_idx;
    cnt = g_cd_ring_queued_cnt;
    rem = g_cd_ring_rem_sectors;
    ptrs = g_cd_ring_ptrs;
    idx++;
    if (idx >= 16) {
        idx = 0;
    }
    g_cd_ring_write_idx = idx;
    g_cd_ring_cur_dst = ptrs[idx];
    cnt++;
    rem--;
    g_cd_ring_queued_cnt = cnt;
    g_cd_ring_rem_sectors = rem;
    if (cnt >= 16 || rem == 0) {
        return 1;
    }
    return 0;
}
