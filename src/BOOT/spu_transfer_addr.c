#include "boot_internal.h"

/* Original emits sw rather than sh; keep int view against libspu's unsigned short _spu_tsa. */
extern int _spu_tsa;

int spu_set_transfer_addr(int addr)
{
    _spu_tsa = (unsigned int)addr >> 3;
    return addr;
}
