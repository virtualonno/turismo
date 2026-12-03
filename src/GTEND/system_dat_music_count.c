/* The number of music tracks the loaded system.dat lists. */
#include "gtend_internal.h"

typedef struct {
    char id[12];
    short course_count;
    short car_count;
    short extra_u16_count;
    short music_count;
} SystemDatPrefix;


int system_dat_music_count_gtend(void)
{
    return ((SystemDatPrefix *)g_system_dat_buf)->music_count;
}
