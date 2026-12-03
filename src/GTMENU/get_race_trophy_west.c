#ifdef VERSION_WEST
#ifdef VERSION_EU
#define CUP_RESULTS g_gtmenu_eu_cup_results
#else
#define CUP_RESULTS g_gtmenu_us_cup_results
#endif
extern int CUP_RESULTS;

int get_race_trophy(int race_idx)
{
    return *(unsigned char *)((int)&CUP_RESULTS + race_idx);
}
#endif
