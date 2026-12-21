#ifndef LINEAR_CURVE_H
#define LINEAR_CURVE_H

/* A piecewise-linear curve of count points evaluated by curve_eval_i32 / eval_engine_curve. */
typedef struct LinearCurve {
    unsigned short count;
    char extrap_lo;
    char extrap_hi;
    int *xs;
    int *ys;
} LinearCurve;

extern LinearCurve g_gtmain_aero_drag_curve;

#endif /* LINEAR_CURVE_H */
