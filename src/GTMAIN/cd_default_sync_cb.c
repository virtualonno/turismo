#include "gtmain_internal.h"

int cd_reset_disc_state(void);

int cd_default_sync_cb(int intr_status, int cd_result)
{
    
    

    cd_last_intr = intr_status;
    cd_result = *(int *)cd_result;
    g_gtmain_cd_last_status = cd_result;
    cd_result = cd_result & 0x10;
    if (cd_result != 0) {
        cd_result = cd_reset_disc_state();
    }
    return cd_result;
}

extern short g_gtmain_spu_cd_volume;

void xa_set_cd_volume_shift(int shift)
{
    short *spu;
    int v = g_gtmain_spu_cd_volume >> shift;
    __asm__ volatile("" : "=r"(spu) : "0"((short *)0x1f801c00));
    spu[216] = v;
    spu[217] = v;
}

int iso_dir_cache_reset();

int cd_reset_disc_state(void)
{
    *(char *)&g_gtmain_cd_status_code = 4;
    cd_mode[0] = 0;
    *(char *)&g_gtmain_cd_toc_init_state = 1;
    *(char *)&g_gtmain_cd_disc_type = 0;
    return iso_dir_cache_reset();
}
