/* The car table index of a car code string, or -1. */
#include "gt_config.h"
#include "../gtos_internal.h"
#include <strings.h>
#include "../gtos_domain_decls.h"

void *car_code_string(int index);

int car_code_index(char *code)
{
    int count;
    int i;
    int frame_slot[2]; /* kept: retail binary allocates 8 B untouched stack slot; removing shrinks frame by 8 B. */

#if GT_LOCALE_EU
    count = course_table_count();
#else
    count = car_table_count();
#endif
    if (count <= 0) {
        return -1;
    }
    i = 0;
    do {
        if (strcmp(code, car_code_string(i)) == 0) {
            return i;
        }
        ++i;
    } while (i < count);
    return -1;
}
