#include "../gtmain_internal.h"

int cd_set_read_buffer(char *dst_buf, int byte_len)
{
    int aligned_len;

    aligned_len = byte_len + 3 & -4;
    g_gtmain_cd_read_rem_bytes = aligned_len;
    g_gtmain_cd_read_dst_ptr = (int)dst_buf;
    return (unsigned int)(aligned_len + 0x7ff) >> 0xb;
}
