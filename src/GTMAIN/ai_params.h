#ifndef GTMAIN_AI_PARAMS_H
#define GTMAIN_AI_PARAMS_H

/* Computer-driver speed-interpolated steering/throttle parameters. */
typedef struct {
    short brake_grip_scale;
    short corner_speed_scale;
    int corner_speed_bias;
    short yaw_error_gain;
    short oversteer_throttle_gain;
    short oversteer_brake_gain;
    unsigned short rate; /* 4.12 fixed point per unit of speed */
    int from;
    int to;
} AiParams;

int ai_lerp_by_speed(AiParams *p, int speed);

#endif
