/* At start: reset the hardware and libraries, load system.dat, restore the saved state
 * from SPU RAM. */

#include <sys/types.h>
#include <libetc.h>
#include <libgte.h>
#include <libgpu.h>
#include <libcd.h>
#include <libapi.h>
#include <libpress.h>
#include "gtos_state.h"

#include "cd_directory.h"
#include "gtmenu_internal.h"
static char g_gtmenu_jp_cd_root_buf[0x800];
extern char g_system_dat_buf[16384];
void gtosInit(GtosSpuState *state);
int vsync_mgr_init(int mode);

void gtmenu_hw_init(void)
{
    ResetCallback();
    CdInit();
    sound_init();
    InitCARD(0);
    StartCARD();
    _bu_init();
    pad_hw_init();
    ResetGraph(3);
    DecDCTReset(0);
    InitGeom();
    vsync_mgr_init(1);
    mc_events_open();
    cd_dir_root_buf = g_gtmenu_jp_cd_root_buf;
    cd_set_mode(2);
    load_system_dat("system.dat", g_system_dat_buf, 0x4000);
    gtosInit((GtosSpuState *)g_gtmenu_gtos_player_state);
    gtmenu_sound_init();
}
