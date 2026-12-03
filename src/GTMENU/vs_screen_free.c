#include "vs_screen.h"
#include "heap.h"

struct VsState;
extern struct VsState *g_gtmenu_vs_state_ptr;
void mc_request_finish(void *req);

void vs_screen_free(void)
{
    mc_request_finish((int)g_gtmenu_vs_state_ptr + 0x16);
    heap_free((void *)g_gtmenu_vs_state_ptr);
    heap_free(g_gtmenu_vs_save_buf_ptr);
}
