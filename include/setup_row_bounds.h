#ifndef SETUP_ROW_BOUNDS_H
#define SETUP_ROW_BOUNDS_H

typedef union {
    struct { short left, top, right, bottom; } edges;
    int words[2];
} SetupRowBounds;

#endif
