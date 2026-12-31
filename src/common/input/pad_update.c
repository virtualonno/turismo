#include "gt_config.h"
#include "pad_input.h"
#include "gt_crt.h"

#if GT_PROG_GTOS
int pad_act_poll_all(PadMgr *mgr);
#else
int pad_poll_ports(int state);
#endif

unsigned char *pad_raw_buffer(unsigned int port);

/* Snapshot both receive buffers before polling; report slots that changed
   presence and tally the connected controllers by type. */
#if GT_PROG_GTOS
#define PAD_UPDATE_FN gtos_pad_update
#else
#define PAD_UPDATE_FN pad_update
#endif

int PAD_UPDATE_FN(void)
{
    PadMgr *mgr;
    int present;
    int previous;
    int changed;
    int slot;
    int one;
    unsigned char type;

    crt_memcpy(g_pad_snapshot_buf, PAD_DMA_BUFFERS, sizeof(g_pad_snapshot_buf));
    mgr = (PadMgr *)PAD_MANAGER;
    crt_memset(mgr->type_count, 0, sizeof(mgr->type_count));
#if GT_PROG_GTOS
    present = pad_act_poll_all(mgr);
#else
    present = pad_poll_ports((int)mgr);
#endif
    slot = 0;
    one = 1;
    previous = mgr->present;
    mgr->present = present;
    changed = previous ^ present;
    mgr->changed = changed;
    do {
        type = 0;
        if ((one << slot) & present) {
            type = pad_raw_buffer(slot)[1];
            mgr->type_count[type >> 4]++;
        }
        mgr->type[slot] = type;
        slot++;
    } while (slot < 8);
    return changed;
}
