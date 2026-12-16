#ifndef PAGE_BOX_TABLE_H
#define PAGE_BOX_TABLE_H

#include "../src/GTMENU/page_node.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

extern void apply_page_tag(TagNode *node);
extern void draw_page_box(u_long *ot, PageBox *box);
extern void draw_page_table(void *ot, PageTable **table_p);

#endif
