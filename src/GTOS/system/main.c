#include "gt_config.h"
#include "region.h"
#include "gt_ui_manifests.h"
#include "../system_dat.h"
#include "system/heap.h"
#include <sys/types.h>
#include "../gtos_internal.h"
#include "system/gtos_state.h"
#if GT_LOCALE_WEST
#include <stdio.h>
#endif
#include <libapi.h>
#include <libcd.h>
#include <libetc.h>
#include <libgte.h>
#include <libgpu.h>
#include <libpress.h>
#include "callback.h"
#include "graphics/graphics_decls.h"
#include "audio/audio_decls.h"
#include "movie/movie.h"
#include "cd/cd_decls.h"
#include "system/system_decls.h"
#include "screens/screens_decls.h"
#include "audio/gt_sound.h"
#include "../gtos_data_externs.h"

/* Entry point: starts the libraries, restores the state block from SPU RAM, loads system.dat and enters the main loop. */

#if GT_LOCALE_WEST
extern HeapBlock *g_crt_heap_end;
static const char s_system_dat[] = "system.dat";
#else
const char s_system_dat[] = "system.dat";
#endif
static VSyncNode sound_node;

struct PadConfig;
#if GT_LOCALE_WEST
void seq_set_master_volume(unsigned short vol);
#endif
void pad_sys_init(void);

#if GT_LOCALE_WEST
void apply_volume(void)
{
    int effects = (g_gtos_sfx_volume_level * 16384) / 255;
    int sequence = (g_gtos_bgm_volume_level * 16384) / 255;
    int cd = (g_gtos_bgm_volume_level * 32767) / 255;

    sample_volume = effects;
    seq_set_master_volume(sequence);
    cd_audio_volume = cd;
    spu_set_cd_volume(0);
}
#endif

static inline void gtos_main_log_heap(void)
{
#if GT_LOCALE_WEST
    unsigned int area = (unsigned int)g_crt_heap_end;
    unsigned int size = g_crt_heap_cur;
    unsigned int end = area + size;

    printf("Heap: area = %08X, size = %08X, end = %08X\n", area, size, end);
    printf("Menu: other = %08X\n", 0x28730);
    if (end > 0x801eff00U) {
        printf("Warning: not enough memory.\n");
    }
#endif
}

static inline void gtos_main_apply_initial_volume(void)
{
#if GT_LOCALE_WEST
    apply_volume();
#endif
}

static inline void gtos_main_init_cd_volume(void)
{
#if !GT_LOCALE_WEST
    cd_audio_volume = 32767;
#endif
}

static inline void gtos_main_run_shell(void)
{
#if GT_LOCALE_WEST
    for (;;) {
        gtos_main_loop();
    }
#else
    gtos_main_loop();
#endif
}

int main(int argc, char **argv)
{
    char *stateBase;
    unsigned char *opening_played;
    gtos_main_log_heap();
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
    sound_node.fn = sound_vsync;
    sound_node.prio = -1;
    vsync_cb_register(&sound_node);
    seq_driver_init();
    sound_set_rate(FPS_FULL);
    seq_set_rate(FPS_FULL);
    spu_set_reverb_mode(4);
    spu_set_reverb_enable(1);
    gtos_main_apply_initial_volume();
    stateBase = &g_gtos_exec_launch_kind;
    g_gtos_exec_arcade_mode = 0;
    pad_config_init_default(stateBase - GTOS_PAD_CFG_P1_BACK_OFF);
    pad_config_init_default(stateBase - GTOS_PAD_CFG_P2_BACK_OFF);
    system_data_load(s_system_dat, g_system_dat_buf, 16384);
    stream_file_locate();
    load_sfx_bank(0);
    music_file_init();
    spu_set_cd_enable(1);
    gtos_main_init_cd_volume();
    opening_played = (unsigned char *)stateBase - 27576;
    if (*opening_played == 0) {
        *opening_played = 1;
        fade_to_black();
        play_opening_movie();
    }
    spu_set_reverb_volume(10922, 10922);
    gtos_main_run_shell();
}
