extern int g_gtos_sysdat_course_count;

int course_table_count(void)
{
    int count;

    count = *(short *)&g_gtos_sysdat_course_count;
    return count;
}
