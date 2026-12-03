#include <strings.h>

char *strip_arcade_prefix(char *str)
{
    if (strncmp(str, "ARCADE ", 7) == 0) {
        str += 7;
    }
    return str;
}
