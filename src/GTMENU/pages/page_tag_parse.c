#include "gt_config.h"
#include "gt_crt.h"
#include "system/heap.h"
#include "../link_area.h"
#include "../page_node.h"
#include "../gtmenu_internal.h"

PageNodeList *alloc_page_node_list(void)
{
    PageNodeList *list;

    list = (PageNodeList *)heap_alloc(sizeof(PageNodeList));
    crt_memset(list, 0, sizeof(PageNodeList));
    return list;
}

unsigned char *parse_tag_anchor(struct PageNode **doc, unsigned char *p)
{
    char b1[64];
    char b2[64];
    int len;
    unsigned char c;
    unsigned char flags;

    c = *p++;
    if ((c & 0x80) != 0) {
        append_page_tag_node(doc, c);
        return p;
    }
    flags = *p++;
    if ((flags & 1) != 0) {
        p = read_page_string(p, b2, &len);
    }
    if ((flags & 2) != 0) {
        p = read_page_string(p, b1, &len);
    }
    append_page_anchor(doc, 0, b1, b2);
    heap_free(b1);
    heap_free(b2);
    return p;
}

#if GT_LOCALE_EU
#define AREA_ADJUST_PAL_Y(c_box) \
    (c_box).s[1] += 16; \
    (c_box).s[3] += 16
#else
#define AREA_ADJUST_PAL_Y(c_box) ((void)(c_box))
#endif

char *parse_tag_area(void *doc, char *p)
{
    char href[64];
    LinkAreaCoords coords;
    short rect[4];
    unsigned short dummy;
    unsigned short len;
    unsigned char shape;
    int id;

    p++;
    shape = *p++;
    p = (char *)read_s16_le(p, &dummy);
    switch (shape) {
    case AREA_RECT:
        p = (char *)read_s16_le(p, &coords.s[0]);
        p = (char *)read_s16_le(p, &coords.s[1]);
        p = (char *)read_s16_le(p, &coords.s[2]);
        p = (char *)read_s16_le(p, &coords.s[3]);
        AREA_ADJUST_PAL_Y(coords);
        break;
    case AREA_CIRCLE:
        p = (char *)read_s16_le(p, &coords.s[2]);
        p = (char *)read_s16_le(p, &coords.s[3]);
        p = (char *)read_s16_le(p, &coords.s[0]);
        AREA_ADJUST_PAL_Y(coords);
        break;
    }
    p = (char *)read_page_string(p, href, &len);
    if (href[0] == 'B' && href[1] == 'P') {
        set_back_page(href);
        return p;
    }
    id = page_widget_type_from_name(href);
    if (id == 0x38) {
        append_link_area(href, shape, &coords);
    } else {
        /* Original: widget AREA tags are always AREA_RECT, initializing all four coords.s[]. */
        rect[0] = coords.s[0];
        rect[1] = coords.s[1];
        rect[2] = coords.s[2] - coords.s[0];
        rect[3] = coords.s[3] - coords.s[1];
        page_widgets_append(id, (struct PageWidgetBox *)rect);
        if (id == 1 || id == 2 || id == 5 || id == 6 || id == 3 || id == 4 || id == 7 || id == 8 || id == 9 || id == 10 || id == 14) {
            append_link_area("LIST_MODE1", shape, &coords);
        } else if (id == 11) {
            append_link_area("LIST_MODE2", shape, &coords);
        }
    }
    return p;
}

/* Skips a BASEFONT tag: its tag byte and the 16-bit value after it. */

char *parse_tag_basefont(char *p)
{
    short value;

    return (char *)read_s16_le((unsigned char *)(p + 1), &value);
}
