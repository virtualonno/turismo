#include <sys/types.h>
#include <libspu.h>
#include "gt_crt.h"
#include "gtmain_internal.h"
void spu_set_transfer_mode();

/* bytes the stored checksum covers; the checksum word follows them */
#if defined(VERSION_US) || defined(VERSION_EU)
#define SUM_SIZE 0xb398
#else
#define SUM_SIZE 0xb394
#endif

/* Original Polyphony name: gtosInit (Test Drive GTMAIN 0x8004c2e0:
 * "gtosInit(%dbyte): %08X %08X: Data initialized\n"). */
void gtosInit(int state_buf)
{
    int edc;

    spu_set_transfer_addr(0x2000);
    spu_set_transfer_mode(0);
    SpuRead(state_buf, 0xb3c0);
    SpuIsTransferCompleted(1);
    edc = compute_edc_checksum(state_buf, SUM_SIZE);
#if defined(VERSION_US) || defined(VERSION_EU)
    if (*(int *)state_buf != 0x47546f73 || *(int *)(state_buf + SUM_SIZE) != edc) {
        crt_memset(state_buf, 0, 0xb3c0);
        *(int *)state_buf = 0x47546f73;
    }
#else
    if (*(int *)state_buf != 0x47544f53 || *(int *)(state_buf + SUM_SIZE) != edc) {
        crt_memset(state_buf, 0, 0xb3c0);
        *(int *)state_buf = 0x47544f53;
    }
#endif
}