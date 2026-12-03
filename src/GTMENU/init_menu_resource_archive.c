/* Indexes the HTML page names held in menu_raw.arc and locates its HTML page
   archive. */
#include "archive.h"
#include "resource_name_index.h"
#include "gtmenu_internal.h"

extern ResourceNameIndex g_gtmenu_html_name_index;

void init_menu_resource_archive(void)
{
    int names_raw;
    int pages_raw;

    /* menu_raw.arc is a "@(#)GT-ARC": entries 0 (the page names) and 5 (the page archive). */
    names_raw = g_gtmenu_raw_arc_base;
    build_resource_name_index(&g_gtmenu_html_name_index, (char *)(names_raw + ((ArchiveHeader *)names_raw)->entries[0].offset));
    pages_raw = g_gtmenu_raw_arc_base;
    g_gtmenu_html_arc_base = pages_raw + ((ArchiveHeader *)pages_raw)->entries[5].offset;
}
