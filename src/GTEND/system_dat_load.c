/* Load system.dat ("@(#)GTENV") into buf and point its table slots at the
   packed tables that follow the header, each starting 4-byte aligned. */
#include "system_dat_def.h"

int cd_file_load_retry(char *name, int buf, unsigned int src_len, unsigned int out_len);
char *skip_len8_records(char *, int);
char *skip_len8_u16_records(char *, int);

#define ALIGN4(p) ((void *)(((unsigned int)(p) + 3) & -4))

int system_dat_load(char *path, void *buf, int size)
{
    SystemDat *s;
    char *p;
    int course_count, car_count, extra_count, music_count, movie_count;

    s = cd_file_load_retry(path, buf, size, 0);
    p = ALIGN4(s + 1);

    course_count = s->course_count;
    s->course_codes = p;
    p = ALIGN4(skip_len8_records(p, course_count));
    s->course_info = p;
    p = ALIGN4(p + course_count * 16);
    s->course_names = p;
    car_count = s->car_count;
    p = ALIGN4(skip_len8_records(p, course_count));

    s->car_codes = p;
    p = ALIGN4(p + (car_count * 6 + 32));
    s->car_colors = p;
    p = ALIGN4(skip_len8_u16_records(p, car_count));
    s->car_names = p;
    extra_count = s->arcade_car_count;
    p = ALIGN4(skip_len8_records(p, car_count));

    s->arcade_cars = p;
    p = ALIGN4(p + extra_count * 2);

    music_count = s->music_count;
    s->music_codes = p;
    p = ALIGN4(skip_len8_records(p, music_count));
    s->music_tracks = p;
    p = ALIGN4(p + music_count * 8);
    s->music_titles = p;
    movie_count = s->movie_count;
    p = ALIGN4(skip_len8_records(p, music_count));

    s->movie_clips = (MovieClip *)p;
    p = ALIGN4(p + movie_count * (int)sizeof(MovieClip));
    s->env_strings = p;

    return 1;
}
