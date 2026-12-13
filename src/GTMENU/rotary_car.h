#ifndef GTMENU_ROTARY_CAR_H
#define GTMENU_ROTARY_CAR_H

/* A rotary-engined car: the first four letters of its car code and its rotor count. */
typedef struct {
    char *code;
    int rotors;
} RotaryCar;

struct CarPreviewViewportRect {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
} __attribute__((aligned(4)));

#endif
