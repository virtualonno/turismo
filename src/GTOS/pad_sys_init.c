#include "gt_crt.h"
#include "gtos_internal.h"

void PadInitDirect(unsigned char *port1, unsigned char *port2);
void PadStartCom(void);

void pad_sys_init(void)
{
    crt_memset(g_gtos_pad_mgr_state, 0, 0x60);
    PadInitDirect((unsigned char *)g_gtos_pad_dma_bufs, (unsigned char *)(g_gtos_pad_dma_bufs + 64));
    PadStartCom();
}
