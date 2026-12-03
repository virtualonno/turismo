#include "gt_crt.h"
#include "page_node.h"
#include "gtmenu_internal.h"

char *parse_tag_td(char *p)
{
    if (*p++ & 0x80) {
        append_page_cell(g_gtmenu_page_cell_cursor.cell);
    } else {
        p = (char *)read_page_cell((unsigned char *)p, new_page_cell());
    }
    return p;
}

char *parse_tag_th(char *p)
{
    if (*p++ & 0x80) {
        append_page_cell(g_gtmenu_page_cell_cursor.cell);
    } else {
        PageCell *obj = new_page_cell();
        obj->flags |= 0x8000;
        p = (char *)read_page_cell((unsigned char *)p, obj);
    }
    return p;
}

extern short g_gtmenu_page_table_row_counts[2];

enum {
    TAG_TR_ALIGN_DEFAULT = 0,
    TAG_TR_ALIGN_ALT = 1,
    TAG_TR_ALIGN_REMAPPED = 2
};

char *parse_tag_tr(unsigned char *p)
{
    unsigned char flags;
    unsigned char val;

    p++;
    flags = *p++;
    if (flags & 1) {
        val = *p++;
        switch (val) {
        case TAG_TR_ALIGN_DEFAULT:
            break;
        case TAG_TR_ALIGN_ALT:
            val = TAG_TR_ALIGN_REMAPPED;
            break;
        }
    }
    if (flags & 2) {
        val = *p++;
        switch (val) {
        case TAG_TR_ALIGN_DEFAULT:
            break;
        case TAG_TR_ALIGN_ALT:
            val = TAG_TR_ALIGN_REMAPPED;
            break;
        }
    }
    if (g_gtmenu_page_active_table_node->data.table->cols < (unsigned short)g_gtmenu_page_table_row_counts[0]) {
        g_gtmenu_page_active_table_node->data.table->cols = g_gtmenu_page_table_row_counts[0];
    }
    g_gtmenu_page_table_row_counts[0] = 0;
    g_gtmenu_page_table_row_counts[1]++;
    return (char *)p;
}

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

char *parse_tag_map(char *p)
{
    char buf[64];
    short len;

    if (*p++ & 0x80) {
        g_gtmenu_page_parse_flags.flags &= ~0x1000;
    } else {
        g_gtmenu_page_parse_flags.flags |= 0x1000;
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
