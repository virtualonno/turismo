#include "gt_crt.h"

int crt_getenv(int name)
{
    int len;
    int entry;
    int val_ptr;

    len = crt_strlen(name);
    entry = crt_env_find(name, len);
    if (entry != 0) {
        val_ptr = entry + len + 1;
    } else {
        val_ptr = 0;
    }
    return val_ptr;
}
