#ifndef PAD_DECODE_PACKET_H
#define PAD_DECODE_PACKET_H

#include "gt_config.h"
#include "input/player_pad.h"
#include "input/input_decls.h"

static inline void gt_pad_decode_packet_inline(PadState *pad, PadPacket *packet)
{
    PadState *p = pad;
#if GT_LOCALE_WEST
    int btn;
    int mask;
    int i;

    if (packet == 0 || packet->status != 0) {
        goto disconnected;
    }
    {
        int raw = ~packet->buttons;
        int type = packet->type & 0xf0;
        btn = raw;
        switch (type) {
        case PAD_TYPE_MOUSE:
        case PAD_TYPE_JUSTIFIER:
        case PAD_TYPE_GUNCON:
        disconnected:
            pad_buttons_clear(pad);
            btn = 0;
            break;
        case PAD_TYPE_NEGCON:
            {
                int a = packet->analog[1];
                int b = packet->analog[2];
                int c = packet->analog[3];
                if (a >= PAD_NEGCON_PRESS_THRESH) {
                    btn |= PAD_BTN_CROSS;
                }
                if (b >= PAD_NEGCON_PRESS_THRESH) {
                    btn |= PAD_BTN_SQUARE;
                }
                if (c >= PAD_NEGCON_PRESS_THRESH) {
                    btn |= PAD_BTN_L1;
                }
            }
            /* fallthrough */
        default:
            pad_buttons_update(pad, btn);
            break;
        }
    }
    mask = 0;
#else
    unsigned short btn;
    int mask;
    int i;

    if (packet == 0 || packet->status != 0) {
        btn = 0;
        pad_buttons_clear(pad);
        mask = 0;
    } else {
        unsigned int h = packet->buttons;
        int raw = ~h;
        btn = raw;
        if ((packet->type & 0xf0) == PAD_TYPE_NEGCON) {
            int a = packet->analog[1];
            int b = packet->analog[2];
            int c = packet->analog[3];
            if (a >= PAD_NEGCON_PRESS_THRESH) {
                btn = raw | PAD_BTN_CROSS;
            }
            if (b >= PAD_NEGCON_PRESS_THRESH) {
                btn |= PAD_BTN_SQUARE;
            }
            if (c >= PAD_NEGCON_PRESS_THRESH) {
                btn |= PAD_BTN_L1;
            }
        }
        pad_buttons_update(pad, btn);
        mask = 0;
    }
#endif
    for (i = 0; i < 16; i++) {
        int bit = 1 << i;
        mask |= bit & pad_repeat_step(&p->key_repeat[i], (unsigned short)(btn & bit));
    }
    p->rep = mask;
}

#endif
