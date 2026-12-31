#include "system/system_decls.h"

/* Empty constructor list: count and terminator, overridden by a linked list. */
void (*__CTOR_LIST__[2])(void);

void __main(void)
{
    /* The original member reserves 16 bytes of BSS for the once flag. */
    static int s_initialized;

    if (!s_initialized) {
        s_initialized = 1;
        __do_global_ctors();
    }
}
