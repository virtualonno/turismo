#ifdef VERSION_WEST
#ifdef VERSION_EU
#define TUNE_CAR_READY g_gtmenu_eu_tune_car_ready
#else
#define TUNE_CAR_READY g_gtmenu_us_tune_car_ready
#endif
#ifdef VERSION_EU
#define GET_RACING_MOD_COLOR_FN get_racing_mod_color_eu
#else
#define GET_RACING_MOD_COLOR_FN get_racing_mod_color_us
#endif
extern char TUNE_CAR_READY;

int GET_RACING_MOD_COLOR_FN(void)
{
    return TUNE_CAR_READY;
}
#endif
