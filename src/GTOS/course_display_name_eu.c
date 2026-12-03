#ifdef VERSION_EU
extern int g_gtos_eu_sysdat_course_names;
char *pstr_skip(char *p, int count);

int course_display_name_eu(int course_index)
{
    return (int)(pstr_skip((char *)g_gtos_eu_sysdat_course_names, course_index) + 1);
}
#endif
