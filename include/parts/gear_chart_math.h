#ifndef GEAR_CHART_MATH_H
#define GEAR_CHART_MATH_H

static __inline__ int mul_q12(int a, int b)
{
    long long p = (long long)a * b;
    if (p < 0) {
        p += 4095;
    }
    return (int)(p >> 12);
}

#endif
