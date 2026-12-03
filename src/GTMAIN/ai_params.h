#ifndef GTMAIN_AI_PARAMS_H
#define GTMAIN_AI_PARAMS_H

/* Computer-driver speed-interpolated steering/throttle parameters. */
typedef struct {
    int lead_padding;
    int pre_gain_padding;
    short f08;
    short f0a;
    short f0c;
    unsigned short rate; /* 4.12 fixed point per unit of speed */
    int from;
    int to;
} AiParams;

int ai_lerp_by_speed(AiParams *p, int speed);

#endif
