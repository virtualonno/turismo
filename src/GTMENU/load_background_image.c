/* Loads a page background: an archive's CLUT and six tiles into VRAM, then sets the background texture. */
#include "heap.h"
#include "gt_crt.h"
#include "page_background.h"
#include "gtmenu_internal.h"

typedef struct {
    short value;
    short stride_pair;
} BgTileField;

extern BgTileField k_gtmenu_bg_tile_x_offsets[6];
extern BgTileField k_gtmenu_bg_tile_y_offsets[6];
extern BgTileField k_gtmenu_bg_tile_widths[6];
extern BgTileField k_gtmenu_bg_tile_heights[6];
extern BgTexRect g_gtmenu_bg_tex_rect;

int load_background_image(const char *name, unsigned int clut_xy, unsigned int img_xy)
{
    void *archive;
    int img_x;
    int img_y;
    int clut_x;
    int clut_y;
    int i;
    int clut_x_slot;
    BgTexRect *rect;
    BackgroundTexture *tex;

    archive = menu_img_load(name);
    img_x = img_xy & 0xffff;
    img_y = img_xy >> 16;
    clut_x = clut_xy & 0xffff;
    clut_y = clut_xy >> 16;
    load_archive_image(archive, 0, clut_x, clut_y, 16, 1);
    for (i = 0; i < 6; i++) {
        load_archive_image(
            archive,
            i + 1,
            img_x + k_gtmenu_bg_tile_x_offsets[i].value,
            img_y + k_gtmenu_bg_tile_y_offsets[i].value,
            k_gtmenu_bg_tile_widths[i].value,
            k_gtmenu_bg_tile_heights[i].value);
    }
    heap_free(archive);
    crt_memset(&g_gtmenu_bg_tex_state, 0, sizeof(g_gtmenu_bg_tex_state));
    rect = &g_gtmenu_bg_tex_rect;
    rect->w = 192;
    rect->h = 480;
    rect->x = img_x;
    rect->y = img_y;
    rect->mode = (rect->mode & ~7U) | 8U;
    clut_x_slot = clut_x / 16;
    tex = &g_gtmenu_bg_tex_state;
    tex->fade_flag = 1;
    tex->fade_timer = 2;
    tex->u.b.clut_x = clut_x_slot;
    tex->u.b.clut_y = clut_y;
    tex->u.b.tp_x = img_x >> 6;
    tex->u.b.tp_y = img_y >> 8;
    tex->u.b.abr = 1;
    tex->u.b.tp = 0;
    return 0;
}
