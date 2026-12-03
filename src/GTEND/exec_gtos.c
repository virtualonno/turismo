/* Leaves the ending: loads gtos.exe, hands the game state over in SPU RAM, stops
   the pads, sound and callbacks, and jumps to the loaded program. */
#include "heap.h"
#include "gtos_state.h"
#include <sys/types.h>
#include <libetc.h>
#include "gtend_internal.h"

extern GtosSpuStateBuf g_gtend_gtos_state;
void gtosExit(GtosSpuState *state);

void exec_gtos(void)
{
    int image;

    heap_init();
    image = cd_file_load_retry((int)"gtos.exe", 0, 0, 0);
    gtosExit(&g_gtend_gtos_state.state);
    pad_shutdown();
    sound_quit();
    vsync_list_shutdown();
    StopCallback();
    psx_exe_launch(image);
}
