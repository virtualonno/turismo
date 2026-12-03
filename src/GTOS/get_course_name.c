#if !defined(VERSION_US) && !defined(VERSION_EU)
/* Course name: entry N of the length-prefixed course name list, past its length byte. */
extern int g_gtos_sysdat_course_names;
char *pstr_skip(char *p, int count);

int get_course_name(int course)
{
    return (int)(pstr_skip((char *)g_gtos_sysdat_course_names, course) + 1);
}
#endif
