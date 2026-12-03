#include "mc_request.h"
#include "save_load_state.h"
#include "gt_crt.h"
#include "heap.h"
#include "gtmenu_internal.h"



void save_load_open(int mode)
{
    crt_memset(&g_gtmenu_saveload_state, 0, sizeof(g_gtmenu_saveload_state));
    g_gtmenu_saveload_state.mode = mode;
    mc_request_init(g_gtmenu_saveload_state.card);
    g_gtmenu_prev_page_id = g_gtmenu_cur_page_id;
    g_gtmenu_cur_page_id = (mode != 0) ? 5 : 4;
    upload_kanji_vram();
    save_load_set_page_gtmenu(0);
    g_gtmenu_saveload_buf_ptr = heap_alloc(0xa000);
}
