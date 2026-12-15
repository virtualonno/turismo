#include "gt_config.h"
#include "system_dat.h"
/* The course table index of a course code string, and a car's machine name. */
#if GT_LOCALE_EU
int car_table_count(void);
int car_display_name(int index);
char *pstr_skip(char *p, int count);
int strcmp(const char *a, const char *b);

int course_index(char *name)
{
    int count;
    int i;
    int stack_slot[2]; /* kept: retail binary allocates 8 B untouched stack slot; removing shrinks frame by 8 B. */

    count = car_table_count();
    if (count <= 0) {
        return -1;
    }
    i = 0;
    do {
        if (strcmp(name, (const char *)car_display_name(i)) == 0) {
            return i;
        }
        ++i;
    } while (i < count);
    return -1;
}

int machine_name(int car)
{
    return (int)(pstr_skip(GTOS_SYSTEM_DAT->car_names, car) + 1);
}
#endif
