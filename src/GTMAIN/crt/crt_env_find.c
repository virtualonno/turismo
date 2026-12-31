/* C runtime environment lookup: the "NAME=value" string whose name is the first len bytes of name. */
#include "gt_crt.h"
#include "../gtmain_internal.h"

char *crt_env_find(const char *name, int len)
{
    char *entry = ((char **)g_system_dat_buf)[0x44 / 4];

    while (*entry != 0) {
        if (entry[len] == '=' && crt_memcmp(entry, name, len) == 0) {
            return entry;
        }
        entry += crt_strlen(entry) + 1;
    }
    return 0;
}
