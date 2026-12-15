#ifndef SOUND_ENTRY_DEF_H
#define SOUND_ENTRY_DEF_H

/* A sound effect table entry: its sample's SPU address, volume, pitch and envelope. */
typedef struct SoundEntry {
    unsigned short ssa;
    short volume;
    unsigned short base_note;
    unsigned short adsr1;
    unsigned char prio;
    unsigned char pad_0[1];
    unsigned char rev;
    unsigned char pad_1[1];
    unsigned char note;
    int adsr;
} SoundEntry;

#endif
