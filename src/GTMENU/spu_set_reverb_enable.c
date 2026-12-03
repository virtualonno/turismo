#include "spu_voice.h"
#include "gtmenu_internal.h"

void spu_set_reverb_enable(int on)
{
    volatile struct SpuRegs *spu = (volatile struct SpuRegs *)0x1f801c00;
    unsigned int v = spu->cnt;
    v &= 0xff7f;
    v |= (on & 1) << 7;
    spu->cnt = v;
}
