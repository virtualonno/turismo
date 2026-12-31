/* The mini-CRT runs the null-terminated destructor list in forward order. */
#include "system/system_decls.h"
typedef void (*Destructor)(void);

extern Destructor __DTOR_LIST__[];
void _crt_exit(int status);
static void __do_global_dtors(void);

void crt_exit(int status)
{
    __do_global_dtors();
    _crt_exit(status);
}

static void __do_global_dtors(void)
{
    Destructor *cursor = __DTOR_LIST__;

    while (*cursor)
        (*cursor++)();
}
