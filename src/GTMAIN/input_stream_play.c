#include "input_stream.h"
/* Playing an input stream back into a pad, a frame at a time. */

void input_stream_play(struct InputStream *stream, PlayerPad *pad)
{
    unsigned int analog, buttons, steer, pedals;
    int repeat, remaining;
    unsigned char *p, *base;
    unsigned int flags;

    if (!stream)
        return;
    remaining = stream->remaining;
    remaining--;
    if (stream->ended)
        return;

    stream->remaining = remaining;
    if (remaining == 0) {
        stream->ended = 1;
        stream->repeat = 0;
        return;
    }
    analog = stream->pad_flags;
    buttons = stream->buttons;
    steer = stream->steer;
    repeat = stream->repeat;
    pedals = stream->pedals;
    if (repeat-- <= 0) {
        base = stream->data;
        p = base + stream->offset;
        flags = *p++;
        stream->flags = flags;
        if (flags & INPUT_RUN_HAS_PAD_FLAGS)
            stream->pad_flags = analog = *p++;
        if (flags & INPUT_RUN_HAS_BUTTONS)
            stream->buttons = buttons = *p++;
        if (flags & INPUT_RUN_HAS_STEER)
            stream->steer = steer = *p++;
        if (flags & INPUT_RUN_HAS_PEDALS)
            stream->pedals = pedals = *p++;
        repeat = 0;
        if (flags & INPUT_RUN_EXT_REPEAT) {
            repeat = *p++;
            if (repeat & 0x80) {
                repeat &= 0x7f;
                repeat <<= 8;
                repeat |= *p++;
                if (repeat & 0x4000) {
                    repeat &= 0x3fff;
                    repeat <<= 8;
                    repeat |= *p++;
                    if (repeat & 0x200000) {
                        repeat &= 0x1fffff;
                        repeat <<= 8;
                        repeat |= *p++;
                    }
                }
            }
            repeat <<= 3;
        }
        repeat |= flags & INPUT_RUN_REPEAT_MASK;
        stream->offset = p - base;
    }
    stream->repeat = repeat;
    pad->analog = analog;
    pad->buttons = (pad->buttons & 0xff00) | buttons;
    pad->steer = steer;
    pad->throttle = pedals & 15;
    pad->brake = pedals >> 4;
}

/* Writing an input stream's pending run: its header byte, the changed values
 * and, past 7 repeats, the repeat count in one to four bytes. */

void input_stream_put_run(struct InputStream *stream)
{
    unsigned char *base, *p;
    int repeat, n;
    unsigned char flags;
    unsigned char analog, buttons, steer, pedals;
    int high, mid;

    base = stream->data;
    n = stream->offset;
    repeat = stream->repeat;
    p = base + n;
    flags = stream->flags;
    analog = stream->pad_flags;
    buttons = stream->buttons;
    steer = stream->steer;
    pedals = stream->pedals;
    flags = (flags & ~INPUT_RUN_REPEAT_MASK) | (repeat & INPUT_RUN_REPEAT_MASK);
    if (repeat > INPUT_RUN_REPEAT_MASK)
        flags |= INPUT_RUN_EXT_REPEAT;
    *p++ = flags;
    if (flags & INPUT_RUN_HAS_PAD_FLAGS)
        *p++ = analog;
    if (flags & INPUT_RUN_HAS_BUTTONS)
        *p++ = buttons;
    if (flags & INPUT_RUN_HAS_STEER)
        *p++ = steer;
    if (flags & INPUT_RUN_HAS_PEDALS)
        *p++ = pedals;
    if (flags & INPUT_RUN_EXT_REPEAT) {
        repeat >>= 3;
        high = 0;
        mid = 0;
        if (repeat <= 0x1fffff) {
            if (repeat >= 0x4000) {
                high = 0xc0;
                goto three;
            }
            if (repeat >= 0x80) {
                mid = 0x80;
                goto two;
            }
            goto one;
        }
        *p++ = (repeat >> 24) | 0xe0;
    three:
        *p++ = (repeat >> 16) | high;
    two:
        *p++ = (repeat >> 8) | mid;
    one:
        *p++ = repeat;
    }
    n = p - base;
    stream->offset = n;
    stream->size = n;
    if (n >= 8184)
        stream->ended = 1;
}
