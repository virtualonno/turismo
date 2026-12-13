#ifndef REPLAY_RECORD_H
#define REPLAY_RECORD_H

/* A held replay: header fields, then the recording; its stored
   size is 0x356 + length rounded up to 4.  A 2P battle keeps one per player. */
typedef struct {
    int time;
    unsigned char header_before_mode[0x331 - 4];
    unsigned char mode;         /* game mode */
    unsigned char between_mode_and_length[0x34c - 0x332];
    unsigned short length;
    unsigned char recording_body[0x2354 - 0x34e];
} Replay;

#endif
