#include "gt_config.h"
#include "gt_crt.h"
#include "pad_mgr.h"
#include "pad_input.h"

void PadInitDirect(unsigned char *port1, unsigned char *port2);
void PadStartCom(void);

#if GT_PROG_GTOS
void pad_sys_init(void)
#else
void pad_init_direct(void)
#endif
{
    crt_memset(PAD_MANAGER, 0, sizeof(PadMgr));
    PadInitDirect(((PadDmaBuffers *)PAD_DMA_BUFFERS)->port[0], ((PadDmaBuffers *)PAD_DMA_BUFFERS)->port[1]);
    PadStartCom();
}
