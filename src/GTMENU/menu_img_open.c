#include "gt_config.h"
#include "archive.h"
#include "resource_name_index.h"
#include "gtmenu_internal.h"
#include "heap.h"
#include "menu_img_open.h"

static int g_gtmenu_img_arc_toc_ptr;
static int g_gtmenu_img_arc_base_lba;
static MenuResourceNames g_gtmenu_img_name_index;
#if GT_LOCALE_WEST
static struct MenuImgArchiveHandle { int header; int reserved; } image_archive;
#endif
static int g_gtmenu_seq_arc_base_ptr;
static union MenuSeqNameIndex {
    ResourceNameIndex index;
    struct MenuSeqNameStorage { int count, unused; char *lines[30]; } storage;
} g_gtmenu_seq_name_index;

void *archive_read_header(char *path, int *out_lba, void *buf, unsigned int size);

const char g_menu_img_arc[] = "menu_img.arc";

#if GT_LOCALE_WEST
void menu_img_open(int index)
#else
void menu_img_open(void)
#endif
{
    int arc_val;
#if GT_LOCALE_WEST
    ArchiveHeader *arc;
    char *base;
    int lba;
    int loaded;

    arc = (ArchiveHeader *)archive_read_header((char *)g_menu_img_arc, &lba, 0, 0);
    image_archive.header = (int)arc;
    g_gtmenu_img_arc_base_lba = (arc->entries[index].offset >> 11) + lba;
    loaded = (int)archive_read_header(0, &g_gtmenu_img_arc_base_lba, 0, 0);
    base = (char *)g_gtmenu_raw_arc_base;
    arc_val = ((ArchiveHeader *)base)->entries[1].offset;
    g_gtmenu_img_arc_toc_ptr = loaded;
    build_resource_name_index(&g_gtmenu_img_name_index.index, base + arc_val);
#else
    arc_val = g_gtmenu_raw_arc_base;
    build_resource_name_index(&g_gtmenu_img_name_index.index, (char *)(arc_val + ((ArchiveHeader *)arc_val)->entries[1].offset));
    g_gtmenu_img_arc_toc_ptr = (int)archive_read_header((char *)g_menu_img_arc, &g_gtmenu_img_arc_base_lba, 0, 0);
#endif
}

extern const char g_menu_img_arc[];
void *archive_read_entry(char *name, ArchiveHeader *header, int base_sector, int index, void *dst, unsigned int max_size);

int menu_img_load(char *name)
{
    int index;

    index = find_resource_name(&g_gtmenu_img_name_index.index, name);
    return (int)archive_read_entry((char *)g_menu_img_arc, (ArchiveHeader *)g_gtmenu_img_arc_toc_ptr, g_gtmenu_img_arc_base_lba, index, 0, 0);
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

int menu_seq_find(char *name)
{
    int index;
    int arc;

    index = find_resource_name(&g_gtmenu_seq_name_index.index, name);
    arc = g_gtmenu_seq_arc_base_ptr;
    return arc + ((ArchiveHeader *)(arc + (((index << 1) + index) << 2)))->entries[0].offset;
}

void menu_seq_init(void)
{
    int arc_base;
    int seq_raw;

    arc_base = g_gtmenu_raw_arc_base;
    build_resource_name_index(&g_gtmenu_seq_name_index.index, (char *)(arc_base + ((ArchiveHeader *)arc_base)->entries[2].offset));
    seq_raw = g_gtmenu_raw_arc_base;
    g_gtmenu_seq_arc_base_ptr = seq_raw + ((ArchiveHeader *)seq_raw)->entries[3].offset;
}
