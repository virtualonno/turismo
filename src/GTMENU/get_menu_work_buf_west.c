#ifdef VERSION_WEST
#ifdef VERSION_EU
#define CARINFO_CAR_SPEC g_gtmenu_eu_carinfo_car_spec
#else
#define CARINFO_CAR_SPEC g_gtmenu_us_carinfo_car_spec
#endif
extern char CARINFO_CAR_SPEC[];

int get_menu_work_buf(void)
{
    return (int)CARINFO_CAR_SPEC;
}
#endif
