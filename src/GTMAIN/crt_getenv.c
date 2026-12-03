#include "gt_crt.h"

int crt_getenv(int name)
{
    int len;
    int v2;
    int v3;

    len = crt_strlen(name);
    v2 = crt_env_find(name, len);
    if (v2 != 0) {
        v3 = v2 + len + 1;
    } else {
        v3 = 0;
    }
    return v3;
}
