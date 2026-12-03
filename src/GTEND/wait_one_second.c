/* Waits one second: 60 vblanks, 50 in Europe. */
#include <sys/types.h>
#include <libetc.h>
#include "gtend_internal.h"

void wait_one_second(void)
{
    int frame;

    frame = 0;
    do {
        VSync(0);
        ++frame;
#if defined(VERSION_EU)
    } while ((unsigned char)(frame < 0x32) != 0);
#else
    } while ((unsigned char)(frame < 0x3c) != 0);
#endif
}
