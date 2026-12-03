#include "pad_bindings.h"
#include "cd_load.h"

#if defined(VERSION_US) || defined(VERSION_EU)
/* Starts a shuffled play order: position 0, then count, then a random order of 0..count-1. */
void fill_random_order(unsigned char *order, int count);

void init_shuffle(unsigned char *shuffle, int count)
{
    shuffle[0] = 0;
    shuffle[1] = count;
    fill_random_order(shuffle + 2, count);
}
#endif

/* Gives a player's pad bindings their defaults on first use. */

static struct DigitalControllerBindings default_digital_bindings = { { 10, 11, 7, 14, 15, 12, 9, 8, 13 } };
static struct NegconControllerBindings k_boot_default_negcon_bindings = { { 10, 11, 16, 17, 18, 12, 4, 6, 13, -128, 8, 64, 16, -64, 16, -64 } };
static struct AnalogControllerBindings k_boot_default_analog_bindings = { { 10, 11, 18, 14, 15, 12, 9, 8, 13, 0, -1, 0, -1, 14, 15 } };

void init_pad_bindings(PadBindings *bindings)
{
    if (bindings->set == 0) {
        bindings->set = 1;
        bindings->digital = default_digital_bindings;
        bindings->negcon = k_boot_default_negcon_bindings;
        bindings->analog = k_boot_default_analog_bindings;
    }
}

unsigned int g_boot_pad_mgr_state[25];

/* Sets up the CD file load that cd_load_poll then steps. */

void cd_load_start(char *filename, void *dst, unsigned int sector_off, unsigned int max_size)
{
    struct CdLoadReq *req = &g_boot_cd_load_req;

    req->state = CD_LOAD_SEARCH;
    req->filename = filename;
    req->dst = dst;
    req->sector_off = sector_off;
    req->max_size = max_size;
}

int g_boot_session_vsync_ticks;
int g_boot_global_vsync_ticks;
