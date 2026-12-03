#if !defined(VERSION_EU)
extern int g_gtos_sysdat_course_codes;
char *pstr_skip(char *p, int count);

int course_code_string(int course_index)
{
    return (int)(pstr_skip((char *)g_gtos_sysdat_course_codes, course_index) + 1);
}
#endif
