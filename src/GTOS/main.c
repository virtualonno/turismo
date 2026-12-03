/* Entry point: starts the libraries, restores the state block from SPU RAM, loads system.dat and enters the main loop. */
#if !defined(VERSION_US) && !defined(VERSION_EU)

#include <sys/types.h>
#include <libapi.h>
#include <libcd.h>
#include <libetc.h>
#include <libgte.h>
#include <libgpu.h>
#include <libpress.h>
#include "callback.h"
#include "gtos_state.h"

const char s_system_dat[] = "system.dat";
extern short cd_audio_volume;
extern CbNode sound_node;
extern GtosSpuState gtos_state;
extern char g_gtos_exec_launch_kind;
extern signed char g_gtos_exec_arcade_mode;
extern char g_gtos_sysdat_buf[];

void sound_vsync();
void fade_to_black();
void play_opening_movie();
void load_sfx_bank(int index);
void gtos_main_loop();
void gtosInit(GtosSpuState *state);
struct PadConfig;
void pad_config_init_default(struct PadConfig *cfg);
int system_data_load(char *path, void *buf, int size);
void stream_file_locate();
void music_file_init();
void pad_sys_init();
int vsync_list_init(int mode);
void mc_events_open();
void vsync_cb_register(CbNode *node);
void spu_set_cd_enable(int en);
void sound_init();
void sound_set_rate(int rate);
void seq_driver_init();
void seq_set_rate(int rate);
int spu_set_reverb_mode(int mode, ...);
void spu_set_reverb_enable(int on);
void spu_set_reverb_volume(int l, int r);

int main(int argc, char **argv)
{
    char *stateBase;

    ResetCallback();
    CdInit();
    sound_init();
    InitCARD(0);
    StartCARD();
    pad_sys_init();
    _bu_init();
    ResetGraph(3);
    DecDCTReset(0);
    InitGeom();
    vsync_list_init(1);
    mc_events_open();
    gtosInit(&gtos_state);
    {
        void (**cb)(void) = &sound_node.fn;
        cb[0] = sound_vsync;
        ((int *)cb)[1] = -1;
        vsync_cb_register(&sound_node);
    }
    seq_driver_init();
    sound_set_rate(60);
    seq_set_rate(60);
    spu_set_reverb_mode(4);
    spu_set_reverb_enable(1);
    stateBase = &g_gtos_exec_launch_kind;
    g_gtos_exec_arcade_mode = 0;
    pad_config_init_default(stateBase - 116);
    pad_config_init_default(stateBase - 75);
    system_data_load(s_system_dat, g_gtos_sysdat_buf, 16384);
    stream_file_locate();
    load_sfx_bank(0);
    music_file_init();
    spu_set_cd_enable(1);
    cd_audio_volume = 32767;
    if (((unsigned char *)stateBase)[-27576] == 0) {
        ((unsigned char *)stateBase)[-27576] = 1;
        fade_to_black();
        play_opening_movie();
    }
    spu_set_reverb_volume(10922, 10922);
    gtos_main_loop();
}

#endif
