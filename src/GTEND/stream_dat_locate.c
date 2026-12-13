#include <sys/types.h>
#include <libcd.h>
#include <libspu.h>
#include "gt_crt.h"
#include "gtos_state.h"
#include "system_dat_def.h"
#include "gtend_internal.h"

void spu_set_transfer_mode(int mode);

/* Reads the persistent game state block from SPU RAM and reinitializes it if invalid. */
void gtosInit(GtosSpuState *state)
{
    int edc;

    spu_set_transfer_addr(0x2000);
    spu_set_transfer_mode(SPU_TRANSFER_BY_DMA);
    SpuRead((unsigned char *)state, sizeof(*state));
    SpuIsTransferCompleted(SPU_TRANSFER_WAIT);
    edc = gtos_state_checksum(state, (unsigned long)&((GtosSpuState *)0)->checksum);
    if (state->magic != GTOS_STATE_MAGIC || state->checksum != edc) {
        crt_memset(state, 0, sizeof(*state));
        state->magic = GTOS_STATE_MAGIC;
    }
}

/* Load system.dat ("@(#)GTENV") into buf and point its table slots at the
   packed tables that follow the header, each starting 4-byte aligned. */

int cd_file_load_retry(char *name, int buf, unsigned int src_len, unsigned int out_len);
char *skip_len8_records(char *p, int count);
char *skip_len8_u16_records(char *p, int count);

int system_dat_load(char *path, void *buf, int size)
{
    SystemDat *s;
    char *p;
    int course_count, car_count, extra_count, music_count, movie_count;

    s = cd_file_load_retry(path, (int)buf, size, 0);
    p = (void *)(((unsigned int)(s + 1) + 3) & -4);

    course_count = s->course_count;
    s->course_codes = p;
    p = (void *)(((unsigned int)skip_len8_records(p, course_count) + 3) & -4);
    s->course_info = p;
    p = (void *)(((unsigned int)(p + course_count * 16) + 3) & -4);
    s->course_names = p;
    car_count = s->car_count;
    p = (void *)(((unsigned int)skip_len8_records(p, course_count) + 3) & -4);

    s->car_codes = p;
    p = (void *)(((unsigned int)(p + (car_count * 6 + 32)) + 3) & -4);
    s->car_colors = p;
    p = (void *)(((unsigned int)skip_len8_u16_records(p, car_count) + 3) & -4);
    s->car_names = p;
    extra_count = s->arcade_car_count;
    p = (void *)(((unsigned int)skip_len8_records(p, car_count) + 3) & -4);

    s->arcade_cars = p;
    p = (void *)(((unsigned int)(p + extra_count * 2) + 3) & -4);

    music_count = s->music_count;
    s->music_codes = p;
    p = (void *)(((unsigned int)skip_len8_records(p, music_count) + 3) & -4);
    s->music_tracks = p;
    p = (void *)(((unsigned int)(p + music_count * 8) + 3) & -4);
    s->music_titles = p;
    movie_count = s->movie_count;
    p = (void *)(((unsigned int)skip_len8_records(p, music_count) + 3) & -4);

    s->movie_clips = (MovieClip *)p;
    p = (void *)(((unsigned int)(p + movie_count * (int)sizeof(MovieClip)) + 3) & -4);
    s->env_strings = p;

    return 1;
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
static int g_gtend_stream_dat_lba;
#endif

int cd_find_file(char *name, CdlFILE *file);

void stream_dat_locate(void)
{
    int cd_file[6];

    do {
    } while (cd_find_file("stream.dat", (CdlFILE *)&cd_file) != 0);
    g_gtend_stream_dat_lba = CdPosToInt((CdlLOC *)&cd_file);
}

/* Point the movie stream at clip `movie` of STREAM.DAT, using system.dat's table
   of (sector_offset, sector_count) pairs. */

void stream_dat_select_movie(int movie)
{
    MovieClip *clip;

    /* kept: offset + base integer add keeps clip in $a0 */
    clip = (MovieClip *)(movie * (int)sizeof(MovieClip) + (int)((SystemDat *)g_system_dat_buf)->movie_clips);
    movie_set_sectors(clip->sector_offset + g_gtend_stream_dat_lba, clip->sector_count);
}

extern int g_gtend_music_file_lba;

void music_file_locate(void)
{
    int cd_file[6];

    spu_set_cd_enable(1);
    if (system_dat_music_count_gtend() != 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        do {
        } while (cd_find_file((char *)get_music_file_path_gtend(), (CdlFILE *)&cd_file) != 0);
        g_gtend_music_file_lba = CdPosToInt((CdlLOC *)&cd_file);
#else
        char *music_path = (char *)get_music_file_path_gtend();
        if (cd_find_file(music_path, (CdlFILE *)&cd_file) == 0) {
            g_gtend_music_file_lba = CdPosToInt((CdlLOC *)&cd_file);
        }
#endif
    }
}

/* Load a disc file as cd_file_load does, retrying until it loads or fails for want
   of memory (errno 12). */


int cd_file_load_retry(char *name, int buf, unsigned int src_len, unsigned int out_len)
{
    int image;

    for (;;) {
        image = cd_file_load(name, buf, src_len, out_len);
        if (image != 0 || errno == 12) {
            break;
        }
        cd_retry_hook_noop();
    }
    return image;
}
