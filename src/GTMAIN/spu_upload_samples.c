#include "sound_driver.h"
#include "gtmain_internal.h"

extern long SpuIsTransferCompleted(long flag);
extern unsigned long SpuWrite(unsigned char *addr, unsigned long size);
void spu_set_transfer_mode(int mode);
void spu_upload_samples(int spu_addr, unsigned char *data, unsigned long size)
{
    if (size != 0) {
        spu_set_transfer_addr(spu_addr);
        spu_set_transfer_mode(0);
        SpuWrite(data, size);
        SpuIsTransferCompleted(1);
    }
}
