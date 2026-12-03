#include "gt_crt.h"

extern unsigned int g_boot_pad_mgr_state;
extern char g_boot_pad_dma_buf[0x80];
void PadInitDirect(unsigned char *port1, unsigned char *port2);
void PadStartCom(void);

void pad_init_direct(void)
{
    crt_memset((int)&g_boot_pad_mgr_state, 0, 0x60);
    PadInitDirect((unsigned char *)g_boot_pad_dma_buf, (unsigned char *)(g_boot_pad_dma_buf + 64));
    PadStartCom();
}
