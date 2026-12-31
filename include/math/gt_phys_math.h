#ifndef GT_PHYS_MATH_H
#define GT_PHYS_MATH_H

/* Truncating signed fixed-point multiplies using signed power-of-2 shifts. */
#define FMUL(a, b) ({ long long _p_fm12 = (long long)(a) * (long long)(b); if (_p_fm12 < 0) _p_fm12 += 4095; (int)(_p_fm12 >> 12); })
#define FMUL_INNER(a, b) ({ long long _p_fm12_in = (long long)(a) * (long long)(b); if (_p_fm12_in < 0) _p_fm12_in += 4095; (int)(_p_fm12_in >> 12); })
#define FMUL_16(a, b) ({ long long _p_fm16 = (long long)(a) * (long long)(b); if (_p_fm16 < 0) _p_fm16 += 65535; (int)(_p_fm16 >> 16); })
#define FMUL32(a, b) ({ int _p_fm32 = (a) * (b); if (_p_fm32 < 0) _p_fm32 += 4095; _p_fm32 >> 12; })
#define FMUL32_16(a, b) ({ int _p_fm32_16 = (a) * (b); if (_p_fm32_16 < 0) _p_fm32_16 += 65535; _p_fm32_16 >> 16; })

static inline int gt_in_sym_limit(int v, int lim)
{
    return ((-lim - v) ^ ((lim - 1) - v)) <= 0;
}

static __inline__ int mul_q12(int a, int b)
{
    long long p = (long long)a * b;
    if (p < 0) {
        p += 4095;
    }
    return (int)(p >> 12);
}

#endif
