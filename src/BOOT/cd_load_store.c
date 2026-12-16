#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libcd.h>
#include "disp_state.h"
#include "cd_load.h"
#include "boot_internal.h"
#include <libspu.h>
#include "gtos_state.h"
#include "psx_hw.h"
#include "cd_load_store.h"
#include "spu_set_transfer_mode.h"

/* Steps a CD file load one frame: find the file, start the read, wait for it. */


static unsigned short g_boot_cd_audio_vol = 0x7fff;
unsigned char g_boot_cd_intr_status = 0;
unsigned char g_boot_cd_pending_cmd = 0;
static unsigned char g_boot_cd_xa_done = 0;
unsigned char g_boot_cd_err_code = 4;
unsigned char g_boot_cd_io_state = 0;
unsigned char g_boot_cd_init_phase = 1;
unsigned char g_boot_cd_disc_type = 0;
int g_boot_cd_setmode_param = 0;
int cd_find_file(char *name, CdlFILE *file);

int cd_load_poll(void)
{
    CdlFILE file;
    struct CdLoadReq *req = &g_boot_cd_load_req;
    int state = req->state;
    int status = 1;

    switch (state) {
    case CD_LOAD_SEARCH:
        if (cd_find_file(req->filename, &file) != 0) {
            status = 2;
        } else {
            int lba = CdPosToInt(&file.pos);
            unsigned int off = req->sector_off;
            unsigned int size = file.size;
            unsigned int max_sz;
            size -= off << 11;
            max_sz = req->max_size;
            lba += off;
            if (max_sz != 0 && max_sz < size) {
                size = max_sz;
                status = 4;
            }
            cd_set_sector_handler(0);
            cd_read_start(req->dst, lba, size);
            state = CD_LOAD_READ;
        }
        break;
    case CD_LOAD_READ:
        if (cd_is_idle() != 0) {
            state = CD_LOAD_DONE;
            status = 0;
            if (g_boot_cd_err_code != 0) {
                state = CD_LOAD_SEARCH;
                status = 3;
            }
        }
        break;
    default:
        status = 0;
        break;
    }

    req->state = state;
    req->status = status;
    return status;
}

int g_boot_prim_buf_idx;
DispState g_boot_disp;

/* Hands the game state to the next executable through SPU RAM. */

extern int g_boot_session_vsync_ticks;

void store_gtos_state(GtosSpuState *state)
{
    int elapsed_seconds;
    int i;
    int base;

    elapsed_seconds = g_boot_session_vsync_ticks / GTOS_STATE_FRAME_RATE;
    state->magic = GTOS_STATE_MAGIC;
    state->elapsed_seconds += elapsed_seconds;
    state->checksum = state_checksum((unsigned char *)state, offsetof(GtosSpuState, checksum));
    i = 0;
    base = SPU_REG_BASE;
    do {
        int off = i * (SPU_VREG_COUNT * 2);
        *(short *)(SPU_REG_BASE + SPU_VREG_VOL_R * 2 + off) = 0;
        *(short *)(off + base + SPU_VREG_VOL_L * 2) = 0;
        i++;
    } while (i < SPU_VOICE_COUNT);
    spu_set_transfer_addr(GTOS_STATE_SPU_ADDR);
    spu_set_transfer_mode(SPU_TRANSFER_BY_DMA);
    SpuWrite((unsigned char *)state, sizeof(*state));
    SpuIsTransferCompleted(SPU_TRANSFER_WAIT);
}
