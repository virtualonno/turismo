#include <sys/types.h>
#include <libspu.h>
#include "gt_crt.h"
#include "gtos_state.h"
#include "pad_config.h"
#include "system_dat_def.h"
#include "gtos_internal.h"

unsigned int calc_edc(const unsigned char *buf, unsigned int len);
int spu_set_transfer_addr(int addr);
void spu_set_transfer_mode(int mode);

/* Loads and validates the persistent session state block stored in SPU RAM. */
void gtosInit(GtosSpuState *state)
{
    int edc;

    spu_set_transfer_addr(0x2000);
    spu_set_transfer_mode(SPU_TRANSFER_BY_DMA);
    SpuRead((unsigned char *)state, sizeof(*state));
    SpuIsTransferCompleted(SPU_TRANSFER_WAIT);
    edc = calc_edc((const unsigned char *)state, (unsigned long)&((GtosSpuState *)0)->checksum);
    if (state->magic != GTOS_STATE_MAGIC || state->checksum != edc) {
        crt_memset(state, 0, sizeof(*state));
        state->magic = GTOS_STATE_MAGIC;
    }
}

/* Fills a controller configuration from the defaults the first time it is used. */

void pad_config_init_default(struct PadConfig *cfg)
{
    if (cfg->initialized == 0) {
        cfg->initialized = 1;
        cfg->digital = k_gtos_default_digital_ctrl_cfg;
        cfg->analog = k_gtos_default_analog_ctrl_cfg;
        cfg->negcon = k_gtos_default_negcon_ctrl_cfg;
    }
}

/* Load system.dat ("@(#)GTENV") into buf and point its table slots at the
   packed tables that follow the header, each starting 4-byte aligned. */

int system_data_load(char *path, void *buf, int size)
{
    SystemDat *s;
    char *p;
    int course_count, car_count, arcade_car_count, music_count, movie_count;

    s = cd_load_file_retry(path, buf, size, 0);
    p = ALIGN4(s + 1);

    course_count = s->course_count;
    s->course_codes = p;
    p = ALIGN4(pstr_skip(p, course_count));
    s->course_info = p;
    p = ALIGN4(p + course_count * 16);
    s->course_names = p;
    car_count = s->car_count;
    p = ALIGN4(pstr_skip(p, course_count));

    s->car_codes = p;
    p = ALIGN4(p + (car_count * 6 + 32));
    s->car_colors = p;
    p = ALIGN4(phalf_list_skip(p, car_count));
    s->car_names = p;
    arcade_car_count = s->arcade_car_count;
    p = ALIGN4(pstr_skip(p, car_count));

    s->arcade_cars = p;
    p = ALIGN4(p + arcade_car_count * 2);

    music_count = s->music_count;
    s->music_codes = p;
    p = ALIGN4(pstr_skip(p, music_count));
    s->music_tracks = p;
    p = ALIGN4(p + music_count * 8);
    s->music_titles = p;
    movie_count = s->movie_count;
    p = ALIGN4(pstr_skip(p, music_count));

    s->movie_clips = (MovieClip *)p;
    p = ALIGN4(p + movie_count * 8);
    s->env_strings = p;

    return 1;
}
