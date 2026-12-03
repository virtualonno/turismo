extern short g_gtos_sysdat_course_count;

int course_table_count(void)
{
    int count;

    count = g_gtos_sysdat_course_count;
    return count;
}
