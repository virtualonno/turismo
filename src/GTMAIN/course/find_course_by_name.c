/* The index of the course whose code is name, or -1. */
#include "gt_crt.h"
#include "../gtmain_internal.h"

int find_course_by_name(char *name)
{
    int count;
    int i;

    count = course_count();
    for (i = 0; i < count; i++) {
        if (strcmp(name, course_code_by_index(i)) == 0) {
            return i;
        }
    }
    return -1;
}
