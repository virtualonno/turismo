#ifndef VERSION_EU
extern int g_gtos_sysdat_car_names;
char *pstr_skip(char *p, int count);

int car_display_name(int index)
{
    return pstr_skip(g_gtos_sysdat_car_names, index) + 1;
}
#endif
