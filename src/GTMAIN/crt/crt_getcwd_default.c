#include "gt_crt.h"
#include "../gtmain_internal.h"

char *crt_getcwd_default(char *buf)
{
    return crt_getcwd(buf, 0x7c);
}
