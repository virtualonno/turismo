/* Leaves the ending: loads gtos.exe, hands the game state over in SPU RAM, stops
   the pads, sound and callbacks, and jumps to the loaded program. */
#include "heap.h"
#include <sys/types.h>
#include <libetc.h>
#include "gtend_internal.h"

extern char g_gtend_gtos_state[];
void gtosExit();

void exec_gtos(void)
{
    int image;

    heap_init();
    image = cd_file_load_retry((int)"gtos.exe", 0, 0, 0);
    gtosExit((int)g_gtend_gtos_state);
    pad_shutdown();
    sound_driver_quit();
    vsync_list_shutdown();
    StopCallback();
    psx_exe_launch(image);
}
