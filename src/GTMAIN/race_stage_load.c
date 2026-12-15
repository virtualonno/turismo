#include "gtmain_internal.h"

void cd_set_drive_mode(unsigned char mode);

void load_race_stage_assets(void)
{
    unsigned char course;
    int sky_id;

    course = *(unsigned char *)&current_course;
    sky_id = *(unsigned char *)course_info_by_index(course) & 0x7f;
    cd_set_drive_mode(0x80);
    load_sky(sky_id);
    load_course(course);
    load_race_car_models();
    build_car_tinted_palettes(course);
}
