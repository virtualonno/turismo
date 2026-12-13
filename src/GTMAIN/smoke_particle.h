#ifndef GTMAIN_SMOKE_PARTICLE_H
#define GTMAIN_SMOKE_PARTICLE_H

#include "vector_math.h"

/* The particle rises as its projected size grows and its shade fades. */
typedef struct SmokeParticle {
    unsigned int uv0, uv1, uv2;
    Vec3i pos;
    short dqa;
    unsigned short dqa_step;
    unsigned short life_decrement;
    unsigned short life;
} SmokeParticle;

#endif
