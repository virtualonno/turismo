#include "spu_voice.h"
#include "gtmenu_internal.h"

void spu_set_reverb_vol(int l, int r)
{
    volatile struct SpuRegs *spu = (volatile struct SpuRegs *)0x1f801c00;
    spu->rvol_l = l;
    spu->rvol_r = r;
}
