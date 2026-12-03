#ifndef SOUND_ENTRY_DEF_H
#define SOUND_ENTRY_DEF_H

/* A sound effect table entry: its sample's SPU address, volume, pitch and envelope. */
typedef struct SoundEntry {
    unsigned short ssa;
    short volume;
    unsigned short base_note;
    unsigned short adsr1;
    unsigned char prio;
    unsigned char after_prio_padding;
    unsigned char rev;
    unsigned char padb;
    unsigned char note;
    unsigned char padd[3];
    int adsr;
} SoundEntry;

#endif
