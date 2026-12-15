#include "gt_config.h"
#include "gtos_internal.h"

#if !GT_LOCALE_EU
int course_table_count(void);
int course_code_string(int course_index);
int strcmp(const char *a, const char *b);

int course_index(char *name)
{
    int count;
    int i;
    int stack_slots[2]; /* kept: retail binary allocates 8 B untouched stack slot; removing shrinks frame by 8 B. */

    count = course_table_count();
    if (count <= 0) {
        return -1;
    }
    i = 0;
    do {
        if (strcmp(name, (const char *)course_code_string(i)) == 0) {
            return i;
        }
        ++i;
    } while (i < count);
    return -1;
}
#endif
