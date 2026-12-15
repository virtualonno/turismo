#ifndef GTMAIN_TACHOMETER_H
#define GTMAIN_TACHOMETER_H

typedef struct {
    short x;
    short y;
} TachPoint;

typedef struct {
    TachPoint pts[4];
} TachTick;

typedef struct Tachometer {
    short redline_rpm;
    short max_rpm;
    short max_rpm_round;
    short num_ticks;
    short redline_idx;
    unsigned char pad_0a[2];
    TachTick ticks[64];
} Tachometer;

void init_tachometer(Tachometer *tach);

#endif
