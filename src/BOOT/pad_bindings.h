#include "pad_mgr.h"

#ifndef PAD_BINDINGS_H
#define PAD_BINDINGS_H




/* A player's button maps, one per controller type; set is nonzero once they
   hold their defaults. The negCon map's last seven bytes are its steer,
   accel and brake calibration. */
typedef struct PadBindings {
    unsigned char set;
    struct DigitalControllerBindings digital;
    struct NegconControllerBindings negcon;
    struct AnalogControllerBindings analog;
} PadBindings;

void init_pad_bindings(PadBindings *bindings);

#endif
