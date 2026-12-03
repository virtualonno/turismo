#include "page_background.h"
#include "read_u24.h"
#include "gtmenu_internal.h"

extern int g_gtmenu_page_link_color;
extern int g_gtmenu_page_alink_color;
extern int g_gtmenu_page_vlink_color;
extern int g_gtmenu_page_body_text_color;
extern int g_gtmenu_page_bg_color;

char *parse_tag_body(PageNode **list, char *stream)
{
    char buf[64];
    int len;
    int need_bg = 1;
    unsigned char flags;

    if ((*stream++ & 0x80) != 0) {
        return stream;
    }
    flags = *stream++;
    if ((flags & 1) != 0) {
        stream = (char *)read_u24_le((unsigned char *)stream, &g_gtmenu_page_alink_color);
    }
    if ((flags & 2) != 0) {
        stream = read_page_string(stream, buf, &len);
        set_page_background_image(list, buf);
        need_bg = 0;
    }
    if ((flags & 4) != 0) {
        stream = (char *)read_u24_le((unsigned char *)stream, &g_gtmenu_page_bg_color);
    }
    if ((flags & 8) != 0) {
        stream = (char *)read_u24_le((unsigned char *)stream, &g_gtmenu_page_link_color);
    }
    if ((flags & 16) != 0) {
        int *p;
        stream = (char *)read_u24_le((unsigned char *)stream, &g_gtmenu_page_body_text_color);
        p = &g_gtmenu_page_cur_text_color;
        p[0] = p[-1];
    }
    if ((flags & 32) != 0) {
        stream = (char *)read_u24_le((unsigned char *)stream, &g_gtmenu_page_vlink_color);
    }
    if (need_bg != 0) {
        set_page_background_color(g_gtmenu_page_bg_color);
    }
    return stream;
}
