#ifdef VERSION_EU
extern int g_gtos_sysdat_car_count;
extern int g_gtos_sysdat_car_names;
int pstr_skip();

int car_table_count(void)
{
    int count;

    count = *(short *)&g_gtos_sysdat_car_count;
    return count;
}

int car_display_name(int car_index)
{
    return pstr_skip(g_gtos_sysdat_car_names, car_index) + 1;
}
#endif
