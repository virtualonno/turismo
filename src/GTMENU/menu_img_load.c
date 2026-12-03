#include "archive.h"
#include "resource_name_index.h"
#include "gtmenu_internal.h"
#include "heap.h"

extern ResourceNameIndex g_gtmenu_img_name_index;
extern const char g_menu_img_arc[];
void * cd_load_archive_entry();

int menu_img_load(char *name)
{
    int index;

    index = find_resource_name(&g_gtmenu_img_name_index, name);
    return cd_load_archive_entry((int)g_menu_img_arc, g_gtmenu_img_arc_toc_ptr, g_gtmenu_img_arc_base_lba, index, 0, 0);
}


void menu_img_load_tim(int name, int clut_xy, int clut_wh, int pixel_xy, int pixel_wh, int pixels_first)
{
    int px_wh;
    int px_first;
    int tim;

    px_wh = pixel_wh;
    px_first = pixels_first;
    tim = menu_img_load(name);
    upload_tim_image(tim, clut_xy, clut_wh, pixel_xy, px_wh, px_first);
    heap_free(tim);
}

extern ResourceNameIndex g_gtmenu_seq_name_index;

int menu_seq_find(char *name)
{
    int index;
    int arc;

    index = find_resource_name(&g_gtmenu_seq_name_index, name);
    arc = g_gtmenu_seq_arc_base_ptr;
    return arc + ((ArchiveHeader *)(arc + ((index << 1) + index << 2)))->entries[0].offset;
}


void menu_seq_init(void)
{
    int arc_base;
    int seq_raw;

    arc_base = g_gtmenu_raw_arc_base;
    build_resource_name_index(&g_gtmenu_seq_name_index, (char *)(arc_base + ((ArchiveHeader *)arc_base)->entries[2].offset));
    seq_raw = g_gtmenu_raw_arc_base;
    g_gtmenu_seq_arc_base_ptr = seq_raw + ((ArchiveHeader *)seq_raw)->entries[3].offset;
}
