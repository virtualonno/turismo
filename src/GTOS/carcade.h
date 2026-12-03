#ifndef CARCADE_H
#define CARCADE_H

#include <sys/types.h>

/* Index of carcade.dat ("@(#)GT-ARC"). Entry offsets are sector-aligned;
   size and f8 are the packed and unpacked byte counts. */
typedef struct {
    u_long offset;
    int size;
    int f8;
} CarcadeEntry;

typedef struct {
    char tag[12];
    char after_tag_gap[2];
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
    int f0;
    int f4;
    int f8;
    int f12;
    signed char f16;
    char pad[3];
};

struct CarcadeTexHdr {
    char pad[14];
    short count;
};

#endif
