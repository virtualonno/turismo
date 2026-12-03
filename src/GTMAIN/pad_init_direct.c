#include "gt_crt.h"
#include "gtmain_internal.h"

void PadInitDirect(unsigned char *port1, unsigned char *port2);
void PadStartCom(void);

void pad_init_direct(void)
{
    crt_memset((int)g_gtmain_pad_driver_state, 0, 0x60);
    PadInitDirect((unsigned char *)g_gtmain_pad_dma_buf, (unsigned char *)(g_gtmain_pad_dma_buf + 64));
    PadStartCom();
}
