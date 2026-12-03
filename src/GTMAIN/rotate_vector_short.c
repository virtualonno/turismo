#include <sys/types.h>
#include <libgte.h>
#include <inline_c.h>

void rotate_vector_short(SVECTOR *out, const MATRIX *matrix, const SVECTOR *in)
{
    int y;

    {
        const volatile unsigned int *m = (const volatile unsigned int *)matrix;
        unsigned int m0, m1;

        m0 = m[0];
        m1 = m[1];
        __asm__ volatile ("ctc2 %0, $0" : : "r"(m0));
        m0 = m[2];
        __asm__ volatile ("ctc2 %0, $1" : : "r"(m1));
        m1 = m[3];
        __asm__ volatile ("ctc2 %0, $2" : : "r"(m0));
        m0 = m[4];
        __asm__ volatile ("ctc2 %0, $3" : : "r"(m1));
        __asm__ volatile ("ctc2 %0, $4" : : "r"(m0));
    }
    gte_ldv0(in);
    __asm__ volatile ("nop; nop; c2 0x486012");
    __asm__ volatile ("swc2 $9, 0(%0)" : : "r"(out) : "memory");
    __asm__ volatile ("mfc2 %0, $10" : "=r"(y));
    __asm__ volatile ("swc2 $11, 4(%0)" : : "r"(out) : "memory");
    out->vy = y;
}
asm("\t.globl\tmatrix_mul_svec\nmatrix_mul_svec = rotate_vector_short\n");
