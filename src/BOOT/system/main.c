/* Entry point: starts the libraries, fills the state block gtos.exe starts
   from, shows the splash while gtos.exe loads, then hands it the state and runs it. */
#include "gt_config.h"
#include "system/gtos_state.h"
#include "../cd_load.h"
#include "../boot_internal.h"
#include "gt_crt.h"

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libcd.h>
#include <libetc.h>
#include <libspu.h>
#include "../boot_domain_decls.h"
#include "system/heap.h"

void pad_init_direct(void);

int main(int argc, char **argv)
{
    char *load_buf;

    ResetCallback();
    CdInit();
    pad_init_direct();
    ResetGraph(3);
    InitGeom();
    vsync_init(1);
    crt_memset(&g_boot_gtos_state.state, 0, sizeof(GtosSpuState));
    g_boot_gtos_state.state.magic = GTOS_STATE_MAGIC;
    g_boot_gtos_state.state.view_scale = 3809;
    g_boot_gtos_state.state.view_volume = 214;
#if GT_LOCALE_US
    g_boot_gtos_state.state.options.west.view_position = 2;
    g_boot_gtos_state.state.options.west.arcade_laps = 1;
    g_boot_gtos_state.state.options.west.sim_laps = 1;
    g_boot_gtos_state.state.options.west.handicap = 1;
    g_boot_gtos_state.state.options.west.sim_handicap = 1;
    g_boot_gtos_state.state.options.west.music_volume = 255;
    g_boot_gtos_state.state.options.west.sfx_volume = 255;
    g_boot_gtos_state.state.selected_language = 6;
    g_boot_gtos_state.state.options.west.speed_unit = 1;
    init_pad_bindings(&g_boot_gtos_state.state.options.west.bindings[0]);
    init_pad_bindings(&g_boot_gtos_state.state.options.west.bindings[1]);
#elif GT_LOCALE_EU
    g_boot_gtos_state.state.options.west.arcade_laps = 1;
    g_boot_gtos_state.state.options.west.sim_laps = 1;
    g_boot_gtos_state.state.options.west.handicap = 1;
    g_boot_gtos_state.state.options.west.sim_handicap = 1;
    g_boot_gtos_state.state.options.west.music_volume = 255;
    g_boot_gtos_state.state.options.west.sfx_volume = 255;
    g_boot_gtos_state.state.options.west.view_position = 0;
    g_boot_gtos_state.state.selected_language = 6;
    init_pad_bindings(&g_boot_gtos_state.state.options.west.bindings[0]);
    init_pad_bindings(&g_boot_gtos_state.state.options.west.bindings[1]);
#else
    g_boot_gtos_state.state.options.jp.jp_arcade_laps = 1;
    g_boot_gtos_state.state.options.jp.jp_sim_laps = 1;
    init_pad_bindings(&g_boot_gtos_state.state.options.jp.bindings[0]);
    init_pad_bindings(&g_boot_gtos_state.state.options.jp.bindings[1]);
#endif
    init_gtos_state_tables();
    load_buf = end;
    cd_load_start("gtos.exe", load_buf, 0, 0);
    show_boot_splash();
    while (cd_load_poll() != 0) {
    }
    SpuInit();
    store_gtos_state(&g_boot_gtos_state.state);
    SpuQuit();
    pad_shutdown();
    vsync_shutdown();
    StopCallback();
    start_program(load_buf);
}

struct CdLoadReq g_boot_cd_load_req;
void (*g_boot_frame_vblank_cb)(void);
