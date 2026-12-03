#include "gtmain_internal.h"

int curve_table_lookup(int, int);

int tire_curve_eval_angle(int curve, int angle)
{
    int ang = wrap_angle(angle);
    short sign;
    int a;
    if (ang < -1024) {
        a = ang + 2048;
        sign = -1;
    } else if (ang < 0) {
        a = -ang;
        sign = -1;
    } else if (ang < 1024) {
        a = ang;
        sign = 1;
    } else {
        a = 2048 - ang;
        sign = 1;
    }
    return sign * (short)curve_table_lookup(curve, (short)a);
}


struct Curve;

int tire_curve_eval_signed(struct Curve *curve, int value)
{
    if (value > 0) {
        value = (unsigned int)value >> 3;
        if ((unsigned int)value > 32767)
            value = 32767;
        return (short)curve_table_lookup(curve, (short)value);
    }
    if (value < 0) {
        value = -(unsigned int)value;
        value = (unsigned int)value >> 3;
        if ((unsigned int)value > 32767)
            value = 32767;
        return -(short)curve_table_lookup(curve, (short)value);
    }
    return 0;
}
