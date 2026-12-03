#include "gtmenu_internal.h"
#include "gt_crt.h"

enum {
    TAG_LIST_STYLE_DEFAULT = 0,
    TAG_LIST_STYLE_ALT = 1,
    TAG_LIST_STYLE_REMAPPED = 2
};

char *parse_tag_ul(unsigned char *p)
{
    unsigned char value;

    p++;
    value = *p;
    switch (value) {
    case TAG_LIST_STYLE_DEFAULT:
        break;
    case TAG_LIST_STYLE_ALT:
        value = TAG_LIST_STYLE_REMAPPED;
        break;
    }
    return (char *)(p + 1);
}

char *parse_tag_ol(unsigned char *p)
{
    unsigned char value;

    p++;
    value = *p;
    switch (value) {
    case TAG_LIST_STYLE_DEFAULT:
        break;
    case TAG_LIST_STYLE_ALT:
        value = TAG_LIST_STYLE_REMAPPED;
        break;
    }
    return (char *)(p + 1);
}

struct PageParseFlagState {
    int flags;
};

char *parse_tag_map(char *p)
{
    char buf[64];
    short len;

    if (*p++ & 0x80) {
        struct PageParseFlagState *s = &g_gtmenu_page_parse_flags;
        s->flags &= ~0x1000;
    } else {
        struct PageParseFlagState *s = &g_gtmenu_page_parse_flags;
        s->flags |= 0x1000;
        p = read_page_string(p, buf, &len);
        add_link_area_group(buf);
    }
    return p;
}

/* Reads a length-prefixed string from a menu page into dst, terminated; returns the bytes after it. */


unsigned char *read_page_string(unsigned char *src, char *dst, unsigned short *len_out)
{
    unsigned short len;
    unsigned char *text;

    text = read_length(src, &len);
    crt_strlcpy(dst, text, len);
    dst[len] = 0;
    *len_out = len;
    return text + len;
}
