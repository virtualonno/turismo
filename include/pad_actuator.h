#ifndef PAD_ACTUATOR_H
#define PAD_ACTUATOR_H

/* One controller slot's actuator (vibration) state. */
typedef struct {
    unsigned char state;
    unsigned char act_cnt;
    unsigned char dirty;
    unsigned char v0;
    unsigned char v1;
    unsigned char buf[2];
    unsigned char pad_0[1];
} ActSlot;

#endif
