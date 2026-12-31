#ifndef SEQUENCER_H
#define SEQUENCER_H

#include "audio/inst_bank.h"
#include "audio/sequence_bank.h"

/* Sequence, track, fade and sequencer driver state. */
struct GtosSeqFade {
    unsigned short count;
    short step;
    short dir;
    short err_dec;
    short err_inc;
    short err;
};

struct GtosSeqTrack {
    unsigned char *ptr;
    int delta;
    unsigned short vol;
    unsigned short cur_vol;
    short pitch;
    unsigned char pad_0[2]; /* nothing reads it */
    unsigned char pan;
    unsigned char prog;
    signed char sp;
    unsigned char *loop_ptr[4];
    unsigned char loop_cnt[4];
};

struct GtosSequence {
    struct GtosSequence *next;
    unsigned short vol;
    unsigned short cur_vol;
    int tempo;
    int acc;
    int step;
    unsigned int ticks;
    struct InstBank *inst;
    struct GtosSeqFade fade;
    struct GtosSeqTrack trk[16];
};

struct GtosSeqSlot {
    struct GtosSequence *seq;
    struct GtosSeqTrack *trk;
    struct Prog *prog;
    struct Sample *smpl;
    int gate;
    unsigned short vol;
    short pitch;
    unsigned char note;
    unsigned char vel;
    unsigned char pan;
    signed char handle;
};

struct GtosSequencer {
    struct GtosSequence *head;
    unsigned short rate;
    unsigned short vol;
    unsigned char next_slot;
    unsigned char after_next_slot_align[3]; /* 3 bytes; nothing reads them */
    struct GtosSeqFade fade;
    struct GtosSeqSlot slots[25];
};

struct BssGtosSequencerSlot {
    struct GtosSequencer state;
    unsigned char pad_0[12];
};

/* Track bytecode command tags, payload masks, and control opcodes. */
#define SEQ_CMD_NOTE            0x80
#define SEQ_CMD_NOTE_MASK       0x7f
#define SEQ_CMD_PITCH           0x40
#define SEQ_CMD_PITCH_MASK      0x3f
#define SEQ_CMD_SHORT_LOOP      0x20
#define SEQ_CMD_SHORT_LOOP_MASK 0x1f

/* Variable-length quantity continuation bit on durations and delta times. */
#define SEQ_VLQ_MORE            0x80
#define SEQ_VLQ_DATA_MASK       0x7f

/* Control opcodes when cmd < 0x20. */
#define SEQ_OP_END              0
#define SEQ_OP_LOOP_BEGIN       1
#define SEQ_OP_LOOP_END         2
#define SEQ_OP_PROGRAM          3
#define SEQ_OP_VOLUME           4
#define SEQ_OP_PAN              5
#define SEQ_OP_TEMPO            6

/* Loop count 255 marks a non-decrementing (infinite) loop. */
#define SEQ_LOOP_INFINITE       255

#define READ_DELTA(tr) do { int b = *(tr)->ptr++; (tr)->delta = b; if (b & 0x80) { (tr)->delta &= 0x7f; do { b = *(tr)->ptr; (tr)->delta = (b & 0x7f) + ((tr)->delta << 7); (tr)->ptr++; } while (b & 0x80); } } while (0)

#endif
