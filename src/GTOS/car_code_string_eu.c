#include "gt_config.h"
#include "system_dat.h"
/* Car code table: the code string of entry idx (6-byte entries after a 32-byte header). */
#if GT_LOCALE_EU

void *car_code_string(int idx)
{
    int off = idx * 6 + 32;
    return GTOS_SYSTEM_DAT->car_codes + off;
}
#endif

#if GT_LOCALE_EU
char *pstr_skip(char *p, int count);

int car_table_count(void)
{
    int count;

    count = GTOS_SYSTEM_DAT->course_count;
    return count;
}

int car_display_name(int index)
{
    return (int)(pstr_skip(GTOS_SYSTEM_DAT->course_codes, index) + 1);
}
#endif
