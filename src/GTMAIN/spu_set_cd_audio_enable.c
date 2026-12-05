#include "gtmain_internal.h"

void spu_set_cd_audio_enable(int en)
{
    unsigned short *spu;
    unsigned int v;
    unsigned int out;

    spu = (unsigned short *)0x1f801c00;
    do {
        en = en != 0;
    } while (0);
    v = spu[213];
    out = v & 0xfffe;
    if (en != 0) {
        out = v | 1;
    }
    spu[213] = out;
}
