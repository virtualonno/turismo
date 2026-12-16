#ifndef PAGE_ELEMENTS_H
#define PAGE_ELEMENTS_H

#include "../src/GTMENU/page_draw.h"
#include "../src/GTMENU/page_layout_types.h"
#include "../src/GTMENU/page_node.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libpress.h>
#include <strings.h>

struct PageLinkSource;
extern void add_page_link_rect(PageRect r, struct PageLinkSource *link_src);
extern void draw_link_underline(void *ot, PageLinkUnderlineRect r);
extern PageCursorPoint draw_page_cached_image(void *ot, PageImage *image);
extern void draw_page_table_borders(void *ot, PageTableBorderLayout **table_p);
extern int load_mdec_image(void *path, RECT *rect);
extern PageCursorPoint load_page_tim_tex(ImgNode *node, int clut_xy, int img_xy);
extern void measure_page_table(LayoutTable **table);

#endif
