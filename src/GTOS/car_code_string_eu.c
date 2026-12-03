/* Car code table: the code string of entry idx (6-byte entries after a 32-byte header). */
#ifdef VERSION_EU
extern unsigned char *g_gtos_sysdat_car_codes;

void *car_code_string(int idx)
{
    int off = idx * 6 + 32;
    return g_gtos_sysdat_car_codes + off;
}
#endif

#ifdef VERSION_EU
extern short g_gtos_sysdat_car_count;
extern int g_gtos_sysdat_car_names;
char *pstr_skip(char *p, int count);

int car_table_count(void)
{
    int count;

    count = g_gtos_sysdat_car_count;
    return count;
}

int car_display_name(int index)
{
    return (int)(pstr_skip((char *)g_gtos_sysdat_car_names, index) + 1);
}
#endif
