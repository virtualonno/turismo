#include "gtos_internal.h"

void xa_stream_set_mode(int mode)
{
    *(char *)&k_gtmain_transmission_left_rect = (char)(mode ^ 0x68);
}

void xa_stream_set_filter(int file_id, int channel_id)
{
    *(char *)&g_gtos_xa_filter_file = file_id;
    *(char *)&g_gtos_xa_filter_channel = channel_id;
}
