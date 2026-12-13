/* Aligns the page's text after an image by the last drawn image's flags. The page
   layout fields are reached from one base each, as the program reaches them. */
#include "page_node.h"
#include "gtmenu_internal.h"

extern unsigned char g_gtmenu_page_cursor_y[];

void apply_text_align(void)
{
    unsigned short *nodes;
    PageImage *image;

    nodes = (unsigned short *)&g_gtmenu_page_last_drawn_nodes;
    image = *(PageImage **)nodes;
    if ((image->flags & 0x20) != 0) {
        unsigned short *cursor_y = &nodes[-53];
        unsigned short *image_height = &nodes[21];
        unsigned short *font_height = &nodes[-17];
        *cursor_y += *image_height - *font_height;
    } else if ((image->flags & 0x08) != 0) {
        unsigned short *cursor = (unsigned short *)g_gtmenu_page_cursor_y;
        unsigned short *image_height = &cursor[74];
        unsigned short *font_height = &cursor[36];
        *cursor += (*image_height >> 1) - *font_height;
    } else if ((image->flags & 0x80) != 0) {
        unsigned short *margin_words = (unsigned short *)g_gtmenu_page_line_margins;
        unsigned short *cursor_x = &margin_words[-40];
        unsigned short *left = &margin_words[16];
        unsigned short v = *left;
        *cursor_x = v;
        margin_words[0] = v;
    }
}
