/* Starts the controllers: clears the pad state and has the BIOS receive
   each port's packets into its own 64-byte buffer. */
#include "gt_crt.h"
#include "gtend_internal.h"

void PadInitDirect();
void PadStartCom();

void pad_init(void)
{
    crt_memset(g_gtend_pad_mgr_buf, 0, 0x60);
    PadInitDirect(g_gtend_pad_dma_bufs, g_gtend_pad_dma_bufs + 64);
    PadStartCom();
}
