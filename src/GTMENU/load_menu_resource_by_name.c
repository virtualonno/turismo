#include "resource_name_index.h"
#include "gtmenu_internal.h"

extern ResourceNameIndex g_gtmenu_html_name_index;

int load_menu_resource_by_name(int res_name)
{
    int v = find_resource_name(&g_gtmenu_html_name_index, (char *)res_name);

    g_gtmenu_last_html_arc_idx = v;
    return decompress_archive_entry(g_gtmenu_html_arc_base, v, g_gtmenu_html_decomp_buf, 0);
}
