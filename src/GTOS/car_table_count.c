#ifndef VERSION_EU
extern int g_gtos_sysdat_car_count;

int car_table_count(void)
{
    int count;

    count = *(short *)&g_gtos_sysdat_car_count;
    return count;
}
#endif
