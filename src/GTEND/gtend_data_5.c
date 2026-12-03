/* Pad auto-repeat config and DualShock actuator alignment table. */

#include "player_pad.h"

KeyRepeat g_gtend_pad_repeat_cfg = { 30, 10, 0 };

unsigned char k_gtend_pad_act_align[8] = {
    0x00, 0x01, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00,
};
