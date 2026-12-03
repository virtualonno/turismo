/* Streaming CD-ROM LZ77 decoder reading through a 16-sector stack ring buffer. */
#define GET_BYTE(out) { \
    if (rem == 0) { \
        if (common_cd_wait_sector() < 0) goto err; \
    } \
    (out) = *cur; \
    pos++; \
    cur++; \
    rem = pos & 0x7ff; \
    if (pos == 0x8000) { \
        pos = 0; \
        cur = &ring[0][0]; \
    } \
}

static __inline__ int common_cd_read_lz_stream_body(
    unsigned char *abort_flag,
    int *err_out,
    unsigned char ***ring_ptrs,
    unsigned char **ring_cur_dst,
    int *ring_write_idx,
    int *ring_queued_cnt,
    int *ring_rem_sectors,
    unsigned char *dst,
    unsigned int offset,
    unsigned int src_len,
    unsigned int out_len)
{
    unsigned char *ptrs[16];
    unsigned char ring[16][2048];
    int ret;
    int i;
    int pos;
    int rem;
    unsigned char *cur;
    unsigned char *d = dst;

    for (i = 0; i < 16; i++) {
        ptrs[i] = ring[i];
    }
    *ring_ptrs = ptrs;
    *ring_cur_dst = ring[0];
    *ring_write_idx = 0;
    *ring_queued_cnt = 0;
    pos = offset & 0x7ff;
    cur = ring[0] + pos;
    *ring_rem_sectors = (pos + src_len + 2047) >> 11;
    common_cd_set_sector_cb(common_cd_sector_cb);
    common_cd_read_start(offset >> 11);
    ret = -1;
    *err_out = 5;
    rem = 0;
    while (out_len != 0) {
        int flags;
        GET_BYTE(flags);
        for (i = 8; out_len != 0 && i != 0; i--, flags >>= 1) {
            if (!(flags & 1)) {
                unsigned char b;
                if (rem == 0) {
                    if (common_cd_wait_sector() < 0) goto err;
                }
                pos++;
                b = *cur++;
                rem = pos & 0x7ff;
                *d++ = b;
                if (pos == 0x8000) {
                    pos = 0;
                    cur = &ring[0][0];
                }
                out_len--;
            } else {
                unsigned int len;
                unsigned int dist;
                unsigned char *src;
                GET_BYTE(len);
                GET_BYTE(dist);
                if (!(dist & 0x80)) {
                    dist &= 0x7f;
                } else {
                    unsigned int hi;
                    int lo;
                    hi = dist & 0x7f;
                    dist = hi << 8;
                    if (rem == 0) {
                        if (common_cd_wait_sector() < 0) goto err;
                    }
                    pos++;
                    lo = *cur++;
                    rem = pos & 0x7ff;
                    dist |= lo;
                    if (pos == 0x8000) {
                        pos = 0;
                        cur = &ring[0][0];
                    }
                }
                len += 3;
                dist += 1;
                src = d - dist;
                if (out_len < len) {
                    len = out_len;
                }
                out_len -= len;
                while (len-- != 0) {
                    *d++ = *src++;
                }
            }
        }
    }
    ret = 0;
    *err_out = 0;
err:
    *abort_flag = 1;
    common_cd_read_wait();
    return ret;
}

#undef GET_BYTE
