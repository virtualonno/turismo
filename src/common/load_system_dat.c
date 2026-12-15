/* Load system.dat ("@(#)GTENV") into buf and point its table slots at the
   packed tables that follow the header, each starting 4-byte aligned. */
#include "system_dat_def.h"

void *cd_load_file_retry(char *path, void *buf, unsigned int size, unsigned int out_len);
char *packed_str_at(char *table, int idx);
char *packed_u16_list_at(char *table, int idx);

int load_system_dat(char *path, void *buf, int size)
{
    SystemDat *sys;
    char *cursor;
    int course_count, car_count, arcade_car_count, bgm_count, movie_count;

    sys = cd_load_file_retry(path, buf, size, 0);
    cursor = ALIGN4(sys + 1);

    course_count = sys->course_count;
    sys->course_codes = cursor;
    cursor = ALIGN4(packed_str_at(cursor, course_count));
    sys->course_info = cursor;
    cursor = ALIGN4(cursor + course_count * 16);
    sys->course_names = cursor;
    car_count = sys->car_count;
    cursor = ALIGN4(packed_str_at(cursor, course_count));

    sys->car_codes = cursor;
    cursor = ALIGN4(cursor + (car_count * 6 + 32));
    sys->car_colors = cursor;
    cursor = ALIGN4(packed_u16_list_at(cursor, car_count));
    sys->car_names = cursor;
    arcade_car_count = sys->arcade_car_count;
    cursor = ALIGN4(packed_str_at(cursor, car_count));

    sys->arcade_cars = (short *)cursor;
    cursor = ALIGN4(cursor + arcade_car_count * 2);

    bgm_count = sys->music_count;
    sys->music_codes = cursor;
    cursor = ALIGN4(packed_str_at(cursor, bgm_count));
    sys->music_tracks = cursor;
    cursor = ALIGN4(cursor + bgm_count * 8);
    sys->music_titles = cursor;
    movie_count = sys->movie_count;
    cursor = ALIGN4(packed_str_at(cursor, bgm_count));

    sys->movie_clips = (MovieClip *)cursor;
    cursor = ALIGN4(cursor + movie_count * 8);
    sys->env_strings = cursor;

    return 1;
}
