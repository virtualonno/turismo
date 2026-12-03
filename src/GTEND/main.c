/* The entry: sets up the hardware and sound, plays the ending unless the state
   handed over says otherwise, then loads the front end again. */

#include "vsync_list.h"
#include "gtos_state.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libcd.h>
#include <libetc.h>
#include "gtend_internal.h"

unsigned int g_crt_heap_buf = 0x20000;

extern CbNode g_gtend_spu_vsync_cb_node;
extern GtosSpuStateBuf g_gtend_gtos_state;

void sound_init(void);
void pad_init(void);
int vsync_list_init(int mode);
void sound_update(void);
void vsync_list_add(CbNode *);
void gtosInit(GtosSpuState *state);
void exec_gtos(void);
int system_dat_load(char *path, void *buf, int size);
void stream_dat_locate(void);
void ending_load_inst_bank(void);
void music_file_locate(void);
void spu_set_cd_enable(int en);
void ending_run(void);

int main(int argc, char **argv)
{
    ResetCallback();
    CdInit();
    sound_init();
    pad_init();
    ResetGraph(3);
    InitGeom();
    vsync_list_init(1);
    g_gtend_spu_vsync_cb_node.fn = sound_update;
    g_gtend_spu_vsync_cb_node.prio = -1;
    vsync_list_add(&g_gtend_spu_vsync_cb_node);
    gtosInit(&g_gtend_gtos_state.state);
    if (g_gtend_gtos_state.state.ending_mode == 0) {
        exec_gtos();
    }
    system_dat_load("system.dat", g_system_dat_buf, 0x4000);
    stream_dat_locate();
    ending_load_inst_bank();
    music_file_locate();
    spu_set_cd_enable(1);
    g_gtend_cd_audio_volume = 0x7fff;
    ending_run();
    exec_gtos();
}
