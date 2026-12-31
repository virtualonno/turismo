/* Set SPU hardware reverb output depth. */
#include "audio/gt_sound.h"

void spu_set_reverb_volume(int left, int right)
{
    volatile struct SpuRegs *spu = (volatile struct SpuRegs *)SPU_REG_BASE;
    spu->rvol_l = left;
    spu->rvol_r = right;
}
