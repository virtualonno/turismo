/* Copy a block of main memory into sound RAM by DMA and wait for completion. */
#include "gt_sound.h"
#include "spu_set_transfer_mode.h"

extern long SpuIsTransferCompleted(long flag);
extern unsigned long SpuWrite(unsigned char *addr, unsigned long size);

int spu_set_transfer_addr(int addr);

void spu_dma_upload(int spu_addr, unsigned char *data, unsigned long size)
{
    if (size != 0) {
        spu_set_transfer_addr(spu_addr);
        spu_set_transfer_mode(0);
        SpuWrite(data, size);
        SpuIsTransferCompleted(1);
    }
}
