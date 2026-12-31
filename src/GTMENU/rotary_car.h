#ifndef GTMENU_ROTARY_CAR_H
#define GTMENU_ROTARY_CAR_H

/* A rotary-engined car: the first four letters of its car code and its rotor count. */
typedef struct {
    char *code;
    int rotors;
} RotaryCar;

extern RotaryCar g_gtmenu_rotary_car_table[12];

struct CarPreviewViewportRect {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
} __attribute__((aligned(4)));

#endif
