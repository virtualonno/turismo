/* Player pad management: initialize repeat timers, resolve raw controller/multitap
 * packet buffers, and decode buttons, edges, and auto-repeat state. */
#include "player_pad.h"

extern KeyRepeat g_key_repeat_default;
extern unsigned char g_pad_snapshot_buf[];
void pad_buttons_clear(PadState *pad);
void pad_buttons_update(PadState *pad, unsigned short buttons);
int pad_repeat_step(KeyRepeat *timer, int pressed);

void player_pad_init(PadState *pad)
{
    int i;

    pad_buttons_clear(pad);
    pad->rep = 0;
    for (i = 0; i < 16; i++) {
        pad->key_repeat[i] = g_key_repeat_default;
    }
}

unsigned char *pad_raw_buffer(unsigned int port)
{
    unsigned char *p = g_pad_snapshot_buf + ((port >> 2) << 6);
    if ((p[1] & 0xf0) == 0x80) {
        p += ((port & 3) << 3) + 2;
    }
    return p;
}

void player_pad_update(PadState *pad, unsigned char *buf)
{
    PadState *p = pad;  /* local alias keeps pad in saved register across pad_repeat_step calls */
#if defined(VERSION_US) || defined(VERSION_EU)
    int btn;
    int mask;
    int i;

    if (buf == 0 || buf[0] != 0) {
        goto disconnected;
    }
    {
        int raw = ~((PadPacket *)buf)->buttons;
        int type = buf[1] & 0xf0;
        btn = raw;
        switch (type) {
        case PAD_TYPE_MOUSE:
        case PAD_TYPE_JUSTIFIER:
        case PAD_TYPE_GUNCON:
        disconnected:
            pad_buttons_clear(pad);
            btn = 0;
            goto update_repeat;
        case PAD_TYPE_NEGCON:
            {
                int analog_i = buf[5];
                int analog_ii = buf[6];
                int analog_l = buf[7];
                if (analog_i >= 0x68) {
                    btn |= 0x4000;
                }
                if (analog_ii >= 0x68) {
                    btn |= 0x8000;
                }
                if (analog_l >= 0x68) {
                    btn |= 0x0400;
                }
            }
            break;
        }
    }
    pad_buttons_update(pad, btn);
update_repeat:
    mask = 0;
#else
    unsigned short btn;
    int mask;
    int i;

    if (buf == 0 || buf[0] != 0) {
        btn = 0;
        pad_buttons_clear(pad);
        mask = 0;
    } else {
        unsigned int h = ((PadPacket *)buf)->buttons;
        int raw = ~h;
        btn = raw;
        if ((buf[1] & 0xf0) == PAD_TYPE_NEGCON) {
            int analog_i = buf[5];
            int analog_ii = buf[6];
            int analog_l = buf[7];
            if (analog_i >= 0x68) {
                btn = raw | 0x4000;
            }
            if (analog_ii >= 0x68) {
                btn |= 0x8000;
            }
            if (analog_l >= 0x68) {
                btn |= 0x0400;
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
