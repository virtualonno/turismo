/* Copies size bytes from data to SPU sound memory at addr by DMA and waits for
   the transfer; does nothing for an empty block. */
#include "gtend_internal.h"

extern long SpuIsTransferCompleted(long flag);
extern unsigned long SpuWrite(unsigned char *addr, unsigned long size);
void spu_set_transfer_mode(int mode);

void spu_dma_upload(int addr, int data, int size)
{
    if (size != 0) {
        spu_set_transfer_addr(addr);
        spu_set_transfer_mode(0);
        SpuWrite((unsigned char *)data, (unsigned long)size);
        SpuIsTransferCompleted(1);
    }
}
