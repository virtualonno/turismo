#ifndef BOX_H
#define BOX_H

typedef union {
    struct {
        short left, top, right, bottom;
    } edges;
    int words[2];
} Box;

#endif
