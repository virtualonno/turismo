#ifndef VERSION_EU
extern short g_gtos_sysdat_car_count;

int car_table_count(void)
{
    int count;

    count = g_gtos_sysdat_car_count;
    return count;
}
#endif

#ifndef VERSION_EU
extern unsigned char *g_gtos_sysdat_car_codes;

void *car_code_string(int index)
{
    int off = index * 6 + 32;
    return g_gtos_sysdat_car_codes + off;
}
#endif
