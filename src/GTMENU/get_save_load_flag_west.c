#ifdef VERSION_WEST
#ifdef VERSION_EU
#define CARWASH_ACTIVE_FLAG g_gtmenu_eu_carwash_active_flag
#else
#define CARWASH_ACTIVE_FLAG g_gtmenu_us_carwash_active_flag
#endif
extern int CARWASH_ACTIVE_FLAG;
int carwash_has_car_west(void)
{
    int active;

    active = *(char *)&CARWASH_ACTIVE_FLAG;
    return active;
}
#endif
