#include "page_layout_types.h"

extern short g_gtmenu_page_font_width;

PageCursorPoint measure_text_span(PageCursorPoint extent, char *text)
{
    int i;
    int w;
    int cw;

    i = 0;
    cw = g_gtmenu_page_font_width;
    w = 0;
    while (text[i] != 0) {
        if ((unsigned char)text[i] & 0x80) {
            w += cw;
            i += 2;
        } else {
            w += cw;
            i++;
        }
    }
    extent.x += w;
    extent.y += g_gtmenu_page_font_vmetrics[0] + g_gtmenu_page_font_vmetrics[1];
    return extent;
}
