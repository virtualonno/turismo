#include "ctors.h"
typedef void (*Constructor)(void);

extern void (*__CTOR_LIST__[2])(void);

void __do_global_ctors(void)
{
    Constructor *cursor;
    Constructor *base;
    unsigned long count = (unsigned long)__CTOR_LIST__[0];
    unsigned int remaining;

    /* A leading -1 denotes a terminated list instead of a stored count. */
    if (count == (unsigned long)-1) {
        for (count = 0; __CTOR_LIST__[count + 1] != 0; ++count)
            ;
    }

    /* Invoke constructors in reverse order, skipping the count slot. */
    remaining = count;
    if (remaining) {
        base = __CTOR_LIST__;
        cursor = base + remaining;
    invoke:
        (*cursor--)();
        if (--remaining)
            goto invoke;
    }
}
