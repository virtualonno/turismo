#include "gt_config.h"
#include "gt_crt.h"
#include "input/pad_mgr.h"
#include "pad_input.h"
#include "input/input_decls.h"


#if GT_PROG_GTOS
#define PAD_INIT_FN pad_sys_init
#else
#define PAD_INIT_FN pad_init_direct
#endif

void PAD_INIT_FN(void)
{
    crt_memset(PAD_MANAGER, 0, sizeof(PadMgr));
    PadInitDirect(((PadDmaBuffers *)PAD_DMA_BUFFERS)->port[0], ((PadDmaBuffers *)PAD_DMA_BUFFERS)->port[1]);
    PadStartCom();
}
