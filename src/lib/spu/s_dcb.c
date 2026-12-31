/*
 * LIBSPU DMA transfer callback registration.
 */
#include <sys/types.h>
#include <libspu.h>
#include "hw/etc_int.h"
#include "hw/spu_int.h"

void _SpuDataCallback(void (*func)(void))
{
    DMACallback(DMA_SPU, func);
}
