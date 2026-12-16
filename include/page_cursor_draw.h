#ifndef PAGE_CURSOR_DRAW_H
#define PAGE_CURSOR_DRAW_H

#include "../src/GTMENU/page_node.h"
#include "player_pad.h"

extern void draw_page_image_or_bg(void *ot, PageImage *node);
extern void draw_page_text(void *ot, PageTextDrawNode **node_p);
extern int send_pad_event(PadState *pad, int port);

#endif
