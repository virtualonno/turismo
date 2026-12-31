#ifndef INPUT_STREAM_H
#define INPUT_STREAM_H

#include "input/player_pad.h"

/* A player pad's input, recorded and played back a frame at a time.  data
 * holds runs: a header byte whose bits 3-6 say which of pad_flags, buttons,
 * steer and pedals follow it, and whose bit 7 says a count of 1-4 bytes
 * follows them; the run's repeat is that count shifted left 3, or'd with
 * header bits 0-2. */
#define INPUT_RUN_REPEAT_MASK    0x07
#define INPUT_RUN_HAS_PAD_FLAGS  0x08
#define INPUT_RUN_HAS_BUTTONS    0x10
#define INPUT_RUN_HAS_STEER      0x20
#define INPUT_RUN_HAS_PEDALS     0x40
#define INPUT_RUN_EXT_REPEAT     0x80

struct InputStream {
    int length;
    int remaining;
    int repeat;
    unsigned short ended;
    unsigned short offset;
    unsigned short size;
    unsigned char flags;
    unsigned char pad_flags;
    unsigned char buttons;
    unsigned char steer;
    unsigned char pedals;           /* throttle low nibble, brake high */
    unsigned char data[1];
};

void input_stream_record(struct InputStream *stream, PlayerPad *pad);
void input_stream_play(struct InputStream *stream, PlayerPad *pad);
void input_stream_put_run(struct InputStream *stream);
void input_stream_finish(struct InputStream *stream);
int input_stream_ended(const struct InputStream *stream);

#endif
