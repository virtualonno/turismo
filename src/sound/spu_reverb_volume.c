/* Set SPU hardware reverb output depth. */
#include "gt_sound.h"

void spu_set_reverb_volume(int left, int right)
{
    volatile struct SpuRegs *spu = (volatile struct SpuRegs *)0x1f801c00;
    spu->rvol_l = left;
    spu->rvol_r = right;
}
