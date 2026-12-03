#ifdef VERSION_US
/* The machine name string for a car index. */
extern int g_gtos_us_sysdat_car_names;
char *pstr_skip(char *p, int count);

int machine_name(int car)
{
    return (int)(pstr_skip((char *)g_gtos_us_sysdat_car_names, car) + 1);
}
#endif
