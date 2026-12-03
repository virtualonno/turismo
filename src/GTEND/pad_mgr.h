#ifndef PAD_MGR_H
#define PAD_MGR_H

#include "pad_actuator.h"

/* The pads seen on both ports, four slots per port for a multitap. */
typedef struct {
    int connected;              /* slot bits; bits 8-9 port, 10-11 multitap */
    int changed;
    unsigned char id[8];        /* each slot's received type byte */
    ActSlot slots[8];
    unsigned char type_count[16];   /* slots connected, by type */
} GtendPadMgr;
typedef GtendPadMgr PadMgr;

#endif
