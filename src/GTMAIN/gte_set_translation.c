#include "gtmain_internal.h"

void gte_set_translation(int *ctx, const int *v)
{
    int a, b;

    if (v == 0) {
        __asm__ volatile ("ctc2 $0, $5");
        __asm__ volatile ("ctc2 $0, $6");
        __asm__ volatile ("ctc2 $0, $7");
    } else {
        const volatile int *tr = v;
        int tx = tr[0];
        int ty = tr[1];
        __asm__ volatile ("ctc2 %0, $5" : : "r"(tx));
        tx = tr[2];
        __asm__ volatile ("ctc2 %0, $6" : : "r"(ty));
        __asm__ volatile (".set noreorder\n\tctc2 %0, $7\n\t.set reorder" : : "r"(tx));
    }
    __asm__ volatile ("cfc2 %0, $5" : "=r"(a));
    __asm__ volatile ("cfc2 %0, $6" : "=r"(b));
    ctx[21] = a;
    __asm__ volatile ("cfc2 %0, $7" : "=r"(a));
    ctx[22] = b;
    ctx[23] = a;
}
