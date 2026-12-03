#include "gt_crt.h"
#include "gtmain_internal.h"

void PadInitDirect();
void PadStartCom();

void pad_init_direct(void)
{
    crt_memset((int)g_gtmain_pad_driver_state, 0, 0x60);
    PadInitDirect((int)g_gtmain_pad_dma_buf, (int)(g_gtmain_pad_dma_buf + 64));
    PadStartCom();
}
