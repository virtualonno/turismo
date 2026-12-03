#include "gtmain_internal.h"

#ifdef VERSION_WEST
#ifdef VERSION_EU
#define CUR_COURSE g_gtmain_eu_current_course
#define LOAD_SKY load_sky_eu
#else
#define CUR_COURSE g_gtmain_us_current_course
#define LOAD_SKY load_sky_us
#endif
extern int CUR_COURSE;
void LOAD_SKY();
int load_race_car_models();
void cd_set_drive_mode();

void load_race_stage_assets_west(void)
{
    unsigned char course;
    int v2;

    course = *(unsigned char *)&CUR_COURSE;
    v2 = *(unsigned char *)course_info_by_index(course) & 0x7f;
    cd_set_drive_mode(0x80);
    LOAD_SKY(v2);
    load_course(course);
    load_race_car_models();
    build_car_tinted_palettes(course);
}
#endif
