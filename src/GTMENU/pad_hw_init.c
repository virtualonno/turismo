#include "gt_crt.h"
#include "gtmenu_internal.h"

void PadInitDirect(unsigned char *port1, unsigned char *port2);
void PadStartCom(void);

void pad_hw_init(void)
{
    crt_memset((int)g_gtmenu_pad_poll_state, 0, 0x60);
    PadInitDirect((unsigned char *)g_gtmenu_pad_dma_buf, (unsigned char *)(g_gtmenu_pad_dma_buf + 64));
    PadStartCom();
}
