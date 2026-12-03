#include "gtmain_internal.h"

int ptr_list_length(int *list)
{
    int i = 0;
    while (list[i] != 0) {
        i++;
    }
    return i;
}
