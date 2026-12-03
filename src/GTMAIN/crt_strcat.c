/* C runtime strcat. */
#include "gt_crt.h"

char *crt_strcat(char *dst, const char *src)
{
    crt_strcpy(dst + crt_strlen(dst), src);
    return dst;
}
