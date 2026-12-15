#include "gt_config.h"
#include "region.h"
#include "gt_ui_manifests.h"
#include "system_dat.h"
#include "heap.h"
#include <sys/types.h>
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
#include "gtos_state.h"

/* Entry point: starts the libraries, restores the state block from SPU RAM, loads system.dat and enters the main loop. */

#if GT_LOCALE_WEST
extern unsigned char g_gtos_bgm_volume_level;
extern unsigned char g_gtos_sfx_volume_level;
extern int sample_volume;
extern unsigned int g_crt_heap_cur;
extern HeapBlock *g_crt_heap_end;
static const char s_system_dat[] = "system.dat";
#else
const char s_system_dat[] = "system.dat";
#endif
extern short cd_audio_volume;
static VSyncNode sound_node;
extern GtosSpuState gtos_state;
extern char g_gtos_exec_launch_kind;
extern signed char g_gtos_exec_arcade_mode;

struct PadConfig;
#if GT_LOCALE_WEST
void seq_set_master_volume(unsigned short vol);
void spu_set_cd_volume(int shift);
#endif
void sound_vsync(void);
void fade_to_black(void);
void play_opening_movie(void);
void load_sfx_bank(int index);
void gtos_main_loop(void);
void gtosInit(GtosSpuState *state);
void pad_config_init_default(struct PadConfig *cfg);
int system_data_load(char *path, void *buf, int size);
void stream_file_locate(void);
void music_file_init(void);
void pad_sys_init(void);
int vsync_list_init(int mode);
void mc_events_open(void);
void vsync_cb_register(VSyncNode *node);
void spu_set_cd_enable(int en);
void sound_init(void);
void sound_set_rate(int rate);
void seq_driver_init(void);
void seq_set_rate(int rate);
int spu_set_reverb_mode(int mode, ...);
void spu_set_reverb_enable(int on);
void spu_set_reverb_volume(int l, int r);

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

int main(int argc, char **argv)
{
    char *stateBase;
    unsigned char *opening_played;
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
#if GT_LOCALE_WEST
    apply_volume();
#endif
    stateBase = &g_gtos_exec_launch_kind;
    g_gtos_exec_arcade_mode = 0;
    pad_config_init_default(stateBase - GTOS_PAD_CFG_P1_BACK_OFF);
    pad_config_init_default(stateBase - GTOS_PAD_CFG_P2_BACK_OFF);
    system_data_load(s_system_dat, g_system_dat_buf, 16384);
    stream_file_locate();
    load_sfx_bank(0);
    music_file_init();
    spu_set_cd_enable(1);
#if !GT_LOCALE_WEST
    cd_audio_volume = 32767;
#endif
    opening_played = (unsigned char *)stateBase - 27576;
    if (*opening_played == 0) {
        *opening_played = 1;
        fade_to_black();
        play_opening_movie();
    }
    spu_set_reverb_volume(10922, 10922);
#if GT_LOCALE_WEST
    for (;;) {
        gtos_main_loop();
    }
#else
    gtos_main_loop();
#endif
}
