#ifndef TIM_BLOCK_H
#define TIM_BLOCK_H

/* PS1 TIM CLUT or pixel block header (12 bytes), immediately followed by pixel/CLUT data. */
typedef struct TimBlock {
    unsigned long bnum;
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
} TimBlock;

/* A CLUT, when present, precedes the image block. */
typedef struct {
    unsigned int id;
    unsigned int flags;
    TimBlock first;
} TimFile;

#define TIM_HAS_CLUT 8

#endif
