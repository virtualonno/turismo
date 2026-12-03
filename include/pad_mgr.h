#ifndef PAD_MGR_H
#define PAD_MGR_H

#include "pad_actuator.h"

/* Slot n is port n / 4, multitap position n % 4. */

typedef struct {
    int present;                    /* bit n: slot n has a pad; 8 + port: the port answered; 10 + port: a multitap */
    int changed;                    /* present bits that changed at the last poll */
    unsigned char type[8];          /* each slot's received type byte, 0 when empty */
    ActSlot slots[8];
    unsigned char type_count[16];   /* slots holding each pad type (the type byte's high nibble) */
} PadMgr;

struct AnalogControllerBindings {
    char b[15];
};

struct DigitalControllerBindings {
    char b[9];
};

struct NegconControllerBindings {
    char b[16];
};

#endif
