/* Start-up: CD, sound, memory card, pad, graphics and the VSync callback list. */
#include "gt_config.h"
#include "region.h"
#include "gt_sound.h"
#include <sys/types.h>
#include <libgte.h>
#include <libapi.h>
#include <libetc.h>
#include <libgpu.h>
#include <libcd.h>
#include "mc_events.h"
#include "psx_hw.h"
#include "gtmain_internal.h"

extern struct VSyncHandler g_gtmain_main_vsync_node;
int vsync_system_init(int mode);

/* The fn and prio words of a VSync list node (struct VSyncNode in vsync_list_add's unit). */
struct VSyncHandler {
    void (*fn)(void);
    unsigned int prio;
};

#if GT_LOCALE_WEST
void load_msg_dat(void);
#endif

void gtmain_init(void)
{
    ResetCallback();
    CdInit();
    sound_init();
    InitCARD(0);
    StartCARD();
    _bu_init();
    pad_init_direct();
    ResetGraph(3);
#if GT_LOCALE_EU
    SetVideoMode(1);
#endif
    InitGeom();
    vsync_system_init(1);
    mc_open_events();
    *(volatile unsigned short *)RCNT2_TARGET_ADDR = 0xffff;
    gtosInit((GtosSpuState *)g_gtmain_runtime_lang_cfg);
    g_gtmain_main_vsync_node.fn = gtmain_audio_tick;
    g_gtmain_main_vsync_node.prio = -1;
    vsync_list_add((struct VSyncNode *)((char *)&g_gtmain_main_vsync_node - 8));
    seq_driver_init();
    sound_set_rate(FPS_FULL);
    seq_set_rate(FPS_FULL);
    spu_set_reverb_mode(4);
    spu_set_reverb_enable(1);
    load_system_dat("system.dat", g_system_dat_buf, 0x4000);
#if GT_LOCALE_WEST
    load_msg_dat();
#endif
}
