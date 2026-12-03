#include "gt_crt.h"
#include "gtos_internal.h"


int mc_read_dir_frames(char *dst)
{
    char buf[128];
    int i;
    for (i = 0; i < 15; i++) {
        if (mc_read_raw_sector(i + 1, buf) == 0) {
            return 0;
        }
        crt_memcpy(dst + i * 32, buf, 32);
    }
    return 1;
}
