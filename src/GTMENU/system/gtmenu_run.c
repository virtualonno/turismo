#include "system/heap.h"
#include "../gtmenu_internal.h"

void gtmenu_run(void)
{
    heap_init();
    gtmenu_init();
    gtmenu_main_loop();
    gtmenu_cleanup();
}
