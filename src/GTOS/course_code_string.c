#include "system_dat.h"
#if !defined(VERSION_EU)
char *pstr_skip(char *p, int count);

int course_code_string(int course_index)
{
    return (int)(pstr_skip(GTOS_SYSTEM_DAT->course_codes, course_index) + 1);
}
#endif
