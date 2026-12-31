#include "../gtmain_internal.h"
#include "../gtmain_data_externs.h"


void video_set_vsync_interval(int interval)
{
    g_gtmain_video_rate_div = interval;
}
