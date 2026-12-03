#include "gt_crt.h"
#include "gtmenu_internal.h"
#include "pad_mgr.h"

typedef struct {
    unsigned int mask;
    unsigned int diff;
    unsigned char types[8];
    unsigned char before_counts_padding[64];
    unsigned char counts[16];
} ControllerPortPollState;

extern char g_gtmenu_pad_latched_buf[];
int pad_scan_ports(PadMgr *mgr);

unsigned int pad_poll_all(void)
{
    ControllerPortPollState *st;
    unsigned int cur;
    unsigned int prev;
    unsigned int diff;
    int i;

    crt_memcpy(g_gtmenu_pad_latched_buf, g_gtmenu_pad_dma_buf, 128);
    st = &g_gtmenu_pad_poll_state;
    crt_memset(st->counts, 0, 16);
    cur = pad_scan_ports(st);
    prev = st->mask;
    st->mask = cur;
    diff = prev ^ cur;
    st->diff = diff;
    for (i = 0; i < 8; i++) {
        unsigned char t = 0;
        if (((1 << i) & cur) != 0) {
            t = pad_get_raw_buf(i)[1];
            st->counts[t >> 4]++;
        }
        st->types[i] = t;
    }
    return diff;
}
