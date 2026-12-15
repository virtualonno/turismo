#include "gt_crt.h"
#include "input_stream.h"
#include "gtmain_internal.h"

void reset_car_buffer(struct InputStream *buf, int keep)
{
    int value;

    if (buf != 0) {
        if (keep == 0) {
            crt_memset(buf, 0, 0x2018);
            value = -1;
        } else {
            crt_memset(&buf->flags, 0, 5);
            value = buf->length;
            buf->ended = 0;
            buf->offset = 0;
            buf->remaining = value;
            value = -1;
        }
        buf->repeat = value;
    }
}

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
        /* kept: break-out do-while(0) avoids +9 insn branch/register divergence under GCC 2.7.2. */
        do {
            if (repeat <= 0x1fffff) {
                if (repeat >= 0x4000) {
                    high = 0xc0;
                } else if (repeat >= 0x80) {
                    mid = 0x80;
                    goto two;
                } else {
                    break;
                }
            } else {
                *p++ = (repeat >> 24) | 0xe0;
            }
            *p++ = (repeat >> 16) | high;
        two:
            *p++ = (repeat >> 8) | mid;
        } while (0);
        *p++ = repeat;
    }
    n = p - base;
    stream->offset = n;
    stream->size = n;
    if (n >= 8184)
        stream->ended = 1;
}

/* Recording a player's pad into an input stream, a frame at a time. */

void input_stream_record(struct InputStream *stream, PlayerPad *pad)
{
    int length;
    unsigned short ended;
    int flags;
    int buttons;
    int analog;
    int steer;
    unsigned char throttle;
    unsigned char brake;
    int low;
    int high;
    int repeat;
    int pedals;

    if (stream == 0) {
        return;
    }
    length = stream->length;
    ended = stream->ended;
    length++;
    if (ended != 0) {
        return;
    }
    stream->length = length;
    flags = 0x78;
    if (pad->connected != 0) {
        analog = pad->analog;
        buttons = (unsigned char)pad->buttons;
        steer = (unsigned char)pad->steer;
        throttle = pad->throttle;
        brake = pad->brake;
        low = throttle & 0xf;
        high = brake & 0xf;
    } else {
        analog = 0;
        buttons = 0;
        steer = 0;
        low = 0;
        high = 0;
    }
    high <<= 4;
    repeat = stream->repeat;
    pedals = low | high;
    if (repeat >= 0) {
        flags &= ~0x78;
        if ((analog & 0xff) != stream->pad_flags) {
            flags |= 8;
        }
        if ((buttons & 0xff) != stream->buttons) {
            flags |= 0x10;
        }
        if ((steer & 0xff) != stream->steer) {
            flags |= 0x20;
        }
        if ((pedals & 0xff) != stream->pedals) {
            flags |= 0x40;
        }
        if ((flags & 0x78) == 0) {
            stream->repeat = repeat + 1;
            return;
        }
        input_stream_put_run(stream);
    }
    stream->flags = flags;
    stream->pad_flags = analog;
    stream->buttons = buttons;
    stream->steer = steer;
    stream->pedals = pedals;
    stream->repeat = 0;
}

/* Close a recorded input stream, writing its pending run. */

void input_stream_finish(struct InputStream *stream)
{
    unsigned short ended;
    int repeat;

    if (stream != 0) {
        ended = stream->ended;
        stream->ended = 1;
        repeat = stream->repeat;
        if (ended == 0 && repeat >= 0) {
            input_stream_put_run(stream);
        }
    }
}

/* End-of-stream query for replay playback. */

int input_stream_ended(const struct InputStream *stream)
{
    return stream != 0 ? stream->ended : 1;
}
