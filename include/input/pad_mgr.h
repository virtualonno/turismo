#ifndef PAD_MGR_H
#define PAD_MGR_H

#include "input/input_decls.h"

/* Slot n is port n / 4, multitap position n % 4. */

typedef struct {
    int present;                    /* bit n: slot n has a pad; 8 + port: the port answered; 10 + port: a multitap */
    int changed;                    /* present bits that changed at the last poll */
    unsigned char type[8];          /* each slot's received type byte, 0 when empty */
    ActSlot slots[8];
    unsigned char type_count[16];   /* slots holding each pad type (the type byte's high nibble) */
} PadMgr;

/* PadInitDirect receives one packet buffer for each physical port. */
typedef struct {
    unsigned char port[2][64];
} PadDmaBuffers;

/* Both programs latch the two 64-byte receive buffers before scanning. */
extern unsigned char g_pad_snapshot_buf[128];
extern char g_gtos_pad_dma_bufs[];
extern char g_gtos_pad_mgr_state[];
extern char g_gtmain_pad_dma_buf[];
extern char g_gtmain_pad_driver_state[];

struct AnalogControllerBindings {
    char b[15];
};

struct DigitalControllerBindings {
    char b[9];
};

struct NegconControllerBindings {
    char b[16];
};

/* A player's button maps, one per controller type; set is nonzero once they
   hold their defaults. The negCon map's last seven bytes are its steer,
   accel and brake calibration. */
typedef struct PlayerPadBindings {
    unsigned char set;
    struct DigitalControllerBindings digital;
    struct NegconControllerBindings negcon;
    struct AnalogControllerBindings analog;
} PlayerPadBindings;


extern void PadInitDirect(unsigned char *port1, unsigned char *port2);
extern int pad_poll_actuator(PadMgr *mgr, int port, int idx);
extern int pad_scan_ports(PadMgr *mgr);

#endif
