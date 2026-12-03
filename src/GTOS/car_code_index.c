/* The car table index of a car code string, or -1. */
#include "gtos_internal.h"
#include <strings.h>

#ifdef VERSION_EU
int course_table_count(void);
#else
int car_table_count(void);
#endif
void *car_code_string(int index);

int car_code_index(char *code)
{
    int count;
    int i;
    int frame_slot[2];

#ifdef VERSION_EU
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
