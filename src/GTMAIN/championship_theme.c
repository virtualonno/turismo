#include "gtmain_internal.h"

enum {
    CHAMP_SERIES_SUNDAY_CUP = 0,
    CHAMP_SERIES_CLUBMAN_CUP = 1,
    CHAMP_SERIES_GT_CUP = 2,
    CHAMP_SERIES_GT_WORLD_CUP = 3,
    CHAMP_SERIES_TUNED_CUP = 4,
    CHAMP_SERIES_NORMAL_CUP = 5,
    CHAMP_SERIES_LIGHTWEIGHT_CUP = 6,
    CHAMP_SERIES_FF_CUP = 7,
    CHAMP_SERIES_FR_CUP = 8,
    CHAMP_SERIES_4WD_CUP = 9,
    CHAMP_SERIES_MEGA_SPEED_CUP = 0xf,
    CHAMP_SERIES_US_VS_JP = 0x10,
    CHAMP_SERIES_UK_VS_JP = 0x11,
    CHAMP_SERIES_UK_VS_US = 0x12,
    CHAMP_SERIES_GV300_ENDURO = 0x13,
    CHAMP_SERIES_SSR11_ENDURO_1 = 0x14,
    CHAMP_SERIES_SSR11_ENDURO_2 = 0x15
};

int championship_result_theme(void)
{
    unsigned char series_id;
    int v2;

    series_id = *(unsigned char *)&g_gtmain_active_series_or_license_class;
    switch (series_id) {
    case CHAMP_SERIES_SUNDAY_CUP:
        v2 = 9;
        break;
    case CHAMP_SERIES_CLUBMAN_CUP:
        v2 = 0xa;
        break;
    case CHAMP_SERIES_GT_CUP:
        v2 = 0xb;
        break;
    case CHAMP_SERIES_TUNED_CUP: case CHAMP_SERIES_LIGHTWEIGHT_CUP:
        v2 = 6;
        break;
    case CHAMP_SERIES_FF_CUP: case CHAMP_SERIES_FR_CUP: case CHAMP_SERIES_4WD_CUP:
        v2 = 4;
        break;
    case CHAMP_SERIES_MEGA_SPEED_CUP:
        v2 = 8;
        break;
    case CHAMP_SERIES_US_VS_JP: case CHAMP_SERIES_UK_VS_JP: case CHAMP_SERIES_UK_VS_US:
        v2 = 5;
        break;
    case CHAMP_SERIES_GT_WORLD_CUP: case CHAMP_SERIES_GV300_ENDURO: case CHAMP_SERIES_SSR11_ENDURO_1:
        v2 = 0xc;
        break;
    case CHAMP_SERIES_NORMAL_CUP: case CHAMP_SERIES_SSR11_ENDURO_2:
        v2 = 7;
        break;
    default:
        v2 = 3;
        break;
    }
    return v2;
}
