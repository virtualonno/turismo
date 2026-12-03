#include "gt_crt.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gtos_internal.h"


void vram_clear_screen(void)
{
    short local_b58[4];
    int row;
    int v2;
    int v3;
    int v4;
    int local_b50[720];

    crt_memset((int)&local_b50, 0, 0xb40);
    DrawSync(0);
    row = 0;
    v2 = 0x3c0;
    v3 = 1;
    v4 = (int)&local_b58;
    do {
        local_b58[0] = 0;
        local_b58[1] = row;
        local_b58[2] = v2;
        local_b58[3] = v3;
        LoadImage(v4, (int)&local_b50);
        DrawSync(0);
        ++row;
        v4 = (int)&local_b58;
    } while ((unsigned char)(row < 0x1e0) != 0);
}
