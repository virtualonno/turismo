/* Aligns the page's text after an image by the last drawn image's flags. The page
   layout fields are reached from one base each, as the program reaches them. */
#include "page_node.h"

extern unsigned char g_gtmenu_page_last_drawn_nodes[];
extern unsigned char g_gtmenu_page_cursor_y[];
extern unsigned char g_gtmenu_page_line_margins[];

void apply_text_align(void)
{
    unsigned char *nodes;
    PageImage *image;

    nodes = g_gtmenu_page_last_drawn_nodes;
    image = *(PageImage **)nodes;
    if ((image->flags & 0x20) != 0) {
        unsigned short *node_words = (unsigned short *)nodes;
        node_words[-53] += node_words[21] - node_words[-17];
    } else if ((image->flags & 0x08) != 0) {
        unsigned short *cursor = (unsigned short *)g_gtmenu_page_cursor_y;
        cursor[0] += (cursor[74] >> 1) - cursor[36];
    } else if ((image->flags & 0x80) != 0) {
        unsigned short *margin_words = (unsigned short *)g_gtmenu_page_line_margins;
        unsigned short v;
        v = margin_words[16];
        margin_words[-40] = v;
        margin_words[0] = v;
    }
}
