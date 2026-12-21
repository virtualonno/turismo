#ifndef CARCADE_H
#define CARCADE_H

#include <sys/types.h>

/* Index of carcade.dat ("@(#)GT-ARC"). Entry offsets are sector-aligned;
   size and unpacked_size are the packed and unpacked byte counts. */
typedef struct {
    u_long offset;
    int size;
    int unpacked_size;
} CarcadeEntry;

typedef struct {
    char tag[12];
    char pad_0[2];
    short count;
    CarcadeEntry entries[1];
} CarcadeIndex;

enum {
    CARCADE_IDLE,
    CARCADE_START,
    CARCADE_READING,
    CARCADE_DONE
};

extern CarcadeIndex *g_gtos_carcade_index;
extern signed char g_gtos_carcade_read_state;

void carcade_read_index(void);
void carcade_read_entry(int entry, int buf);

struct ArcadeDualMenuItem {
    unsigned int flags;
    void *a;
    void *b;
};

struct ArcadeSimpleMenuItem {
    unsigned int flags;
    void *ptr;
};

struct ListHdr {
    unsigned int a;
    unsigned int b;
    void *c;
    unsigned int d;
};

struct MenuHdr {
    unsigned int a;
    void *b;
    unsigned int c;
    unsigned int d;
};

struct CarcadeSlot {
    int texture_addr;
    int texture_unpacked_size;
    int model_addr;
    int model_unpacked_size;
    signed char ready;
    char pad_1[3];
};

struct CarcadeTexHdr {
    char pad_2[14];
    short count;
};

extern struct CarcadeSlot g_gtos_carcade_slots[][4];

#endif
