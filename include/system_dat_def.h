#ifndef SYSTEM_DAT_DEF_H
#define SYSTEM_DAT_DEF_H

#define ALIGN4(p) ((void *)(((unsigned int)(p) + 3) & -4))

/* One STREAM.DAT movie clip entry: (sector_offset, sector_count). */
typedef struct {
    int sector_offset;
    int sector_count;
} MovieClip;

/* Loaded system.dat ("@(#)GTENV") header with relocated table pointers. */
typedef struct {
    char id[12];
    short course_count;
    short car_count;
    short arcade_car_count;
    short music_count;
    short movie_count;
    short after_movie_count_padding;
    char *course_codes;
    char *course_info;
    char *course_names;
    char *car_codes;
    char *car_colors;
    char *car_names;
    short *arcade_cars;
    char *music_codes;
    char *music_tracks;
    char *music_titles;
    MovieClip *movie_clips;
    char *env_strings;
} SystemDat;

#endif /* SYSTEM_DAT_DEF_H */
