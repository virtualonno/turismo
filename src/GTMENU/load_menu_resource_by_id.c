#include "gtmenu_internal.h"


static int load_menu_resource_by_id(int entry_index)
{
    g_gtmenu_last_html_arc_idx = entry_index;
    return decompress_archive_entry(g_gtmenu_html_arc_base, entry_index, (int)g_gtmenu_html_decomp_buf, 0);
}
