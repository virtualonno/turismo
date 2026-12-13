#include "psx_hw.h"
#include "gtmain_internal.h"

void spu_set_cd_audio_enable(int en)
{
    unsigned short *spu;
    unsigned int v;
    unsigned int out;

    spu = (unsigned short *)SPU_REG_BASE;
    do {
        en = en != 0;
    } while (0);
    v = spu[SPU_REG_SPUCNT];
    out = v & (0xffff ^ SPUCNT_CD_MIX);
    if (en != 0) {
        out = v | SPUCNT_CD_MIX;
    }
    spu[SPU_REG_SPUCNT] = out;
}
