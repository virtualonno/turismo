/* Reads a pad's received packet into its button state: buttons held, their
   edges and auto-repeat. A neGcon (type 0x20) also presses Cross, Square and
   L1 when its I, II and L are pressed past 0x68. */

#include "player_pad.h"

void pad_btn_clear();
void pad_btn_update(void *, unsigned short);
int pad_repeat_step(void *, unsigned short);

void player_pad_decode(PadState *pad, PadPacket *packet)
{
    PadState *p = pad;
#if defined(VERSION_US) || defined(VERSION_EU)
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
            pad_btn_clear(pad);
            btn = 0;
            goto update_repeat;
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
            break;
        }
    }
    pad_btn_update(pad, btn);
update_repeat:
    mask = 0;
#else
    unsigned short btn;
    int mask;
    int i;

    if (packet == 0 || packet->status != 0) {
        btn = 0;
        pad_btn_clear(pad);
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
        pad_btn_update(pad, btn);
        mask = 0;
    }
#endif
    for (i = 0; i < 16; i++) {
        int bit = 1 << i;
        mask |= bit & pad_repeat_step(&p->key_repeat[i], btn & bit);
    }
    p->rep = mask;
}
