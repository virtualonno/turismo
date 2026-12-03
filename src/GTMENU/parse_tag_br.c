#include "page_table.h"
#include "page_node.h"
#include "page_break.h"
#include "gtmenu_internal.h"

/* Parses a page's <CAPTION> tag: opening it marks the table and sends the text that follows
 * to the table's caption, closing it ends that. */

void append_page_tag_node(PageNode **list, unsigned char tag);
enum {
    TAG_BR_CLEAR_NONE = 0,
    TAG_BR_CLEAR_LEFT = 1,
    TAG_BR_CLEAR_RIGHT = 2
};

unsigned char *parse_tag_br(PageNode **list, unsigned char *src)
{
    int c;

    src++;
    c = *src;
    if (c == TAG_BR_CLEAR_NONE) {
        append_page_tag_node(list, 14);
    } else {
        switch ((unsigned char)c) {
        case TAG_BR_CLEAR_LEFT:
            break;
        case TAG_BR_CLEAR_RIGHT:
            list = 0;
            break;
        }
    }
    return src + 1;
}

extern PageParseState g_gtmenu_page_parse_flags;

char *parse_tag_caption(void *list, char *src)
{
    int table_flags;
    int align;
    PageTable *table;

    table_flags = 0;
    if ((*src++ & 0x80) != 0) {
        g_gtmenu_page_parse_flags.flags &= ~PAGE_PARSE_IN_CAPTION;
    } else {
        align = *src++;
        if (align == 6) {
            table_flags = 0x20;
        }
        table = g_gtmenu_page_active_table_node->data.table;
        table->flags = table_flags | table->flags;
        g_gtmenu_page_parse_flags.flags |= PAGE_PARSE_IN_CAPTION;
    }
    return src;
}

unsigned char *read_page_string(unsigned char *src, char *dst, unsigned short *len_out);
unsigned char *read_s16_le(unsigned char *p, short *value);
enum {
    TAG_DIV_ALIGN_LEFT = 0,
    TAG_DIV_ALIGN_CENTER = 1,
    TAG_DIV_ALIGN_RIGHT = 2
};

char *parse_tag_div(char *src)
{
    char buf[64];
    unsigned char flags;
    unsigned char value;
    short len = 0;

    if ((*src++ & 0x80) == 0) {
        flags = *src++;
        if (flags & 1) {
            value = *src++;
            switch (value) {
            case TAG_DIV_ALIGN_LEFT:
                break;
            case TAG_DIV_ALIGN_CENTER:
                value = TAG_DIV_ALIGN_RIGHT;
                break;
            }
        }
        if (flags & 2) {
            src = (char *)read_page_string((int)src, (int)buf, (int)&len);
        }
    }
    return src;
}

char *parse_tag_dl(char *cursor)
{
    int tag;

    tag = *cursor;
    cursor = cursor + 1;
    if ((tag & 0x80) == 0) {
        ++cursor;
    }
    return cursor;
}

/* Skips a FONT tag: its tag byte and the 16-bit value after it. */

char *parse_tag_font(void *doc, char *p)
{
    short value;

    return (char *)read_s16_le((unsigned char *)(p + 1), &value);
}

char *parse_tag_heading(void *list, char *src)
{
    unsigned char flags;
    char buf[64];
    unsigned short len;
    int val;

    if ((*src++ & 0x80) == 0) {
        flags = *src++;
        if (flags & 1) {
            src = (char *)read_page_string(src, buf, &len);
        }
        if (flags & 2) {
            val = *src++;
            switch (val) {
            case TAG_DIV_ALIGN_LEFT:
                break;
            case TAG_DIV_ALIGN_CENTER:
                val = TAG_DIV_ALIGN_RIGHT;
                break;
            }
        }
    }
    return src;
}

unsigned char *parse_tag_frameset(void *unused, unsigned char *p)
{
    short size_buf[4];
    int n1;
    int n2;
    int i;

    p++;
    n1 = *(signed char *)p++;
    n2 = *(signed char *)p;
    for (i = 0; i < n1; i++) {
        p = read_s16_le(p, size_buf);
    }
    for (i = 0; i < n2; i++) {
        p = read_s16_le(p, size_buf);
    }
    return p;
}

/* Parses an HR tag into a page box. Its flag byte: 1 sets box flag 0x1000000, 8 a height follows,
   2 a width follows, 4 a width in percent of the line follows. */

extern short g_gtmenu_page_hr_default_height;
extern short g_gtmenu_page_line_margins[];

char *parse_tag_hr(PageNode **doc, unsigned char *p)
{
    int flags = 0;
    short left = g_gtmenu_page_line_margins[0];
    short right = g_gtmenu_page_line_margins[1];
    short w = right - left;
    short h = g_gtmenu_page_hr_default_height;
    unsigned char mask;

    p++;
    mask = *p++;
    if (mask & 1) {
        flags |= 0x1000000;
    }
    if (mask & 8) {
        p = (unsigned char *)read_s16_le(p, &h);
    }
    if (mask & 2) {
        p = (unsigned char *)read_s16_le(p, &w);
    } else if (mask & 4) {
        p = (unsigned char *)read_s16_le(p, &w);
        if (right - left > w) {
            w = (right - left) / 100 * w;
        } else {
            w = (short)(w / 100) * (right - left);
        }
    }
    append_page_box(doc, flags, h, w);
    return (char *)p;
}

char *parse_tag_img(PageNode **doc, unsigned char *p)
{
    int align = 0x20;
    short flags;
    char buf1[64];
    char buf2[64];
    char img_tag[64];
    char skipped_attr[64];
    unsigned short len;
    short attr1, attr2;
    short skipped_short_a, skipped_short_b, skipped_short_c, skipped_short_d, skipped_short_e;

    p++;
    flags = ((signed char)p[1] << 8) | (signed char)p[0];
    p += 2;
    p = (unsigned char *)read_page_string(p, buf1, &len);
    if (flags & 1) {
        p = (unsigned char *)read_page_string(p, skipped_attr, &len);
    }
    if (flags & 2) {
        unsigned char a = *p++;
        if (a == 1 || a == 2) {
            align = 8;
        } else if (a == 3) {
            align = 0x80;
        } else if (a == 5) {
            align = 0x40;
        } else if (a == 4) {
            align = 0x10;
        }
    }
    if (flags & 4) {
        p = (unsigned char *)read_page_string(p, buf2, &len);
    }
    if (flags & 8) {
        p = (unsigned char *)read_s16_le(p, &attr1);
    }
    if (flags & 0x10) {
        p = (unsigned char *)read_s16_le(p, &attr2);
    }
    if (flags & 0x20) {
        p = (unsigned char *)read_s16_le(p, &skipped_short_a);
    }
    if (flags & 0x40) {
        p = (unsigned char *)read_s16_le(p, &skipped_short_b);
    }
    if (flags & 0x80) {
        p = (unsigned char *)read_s16_le(p, &skipped_short_c);
    }
    if (flags & 0x100) {
        p = (unsigned char *)read_s16_le(p, &skipped_short_d);
    }
    if (flags & 0x200) {
        p = (unsigned char *)read_s16_le(p, &skipped_short_e);
    }
    if (flags & 0x400) {
        p = (unsigned char *)read_page_string(p, img_tag, &len);
    }
    append_page_image(doc, align, buf1, img_tag);
    return (char *)p;
}

unsigned char *parse_tag_list_item(unsigned char *data)
{
    unsigned char flags;
    char buf[64];
    short val;
    unsigned short len;

    data++;
    flags = *data++;
    if (flags & 1) {
        data = (unsigned char *)read_s16_le(data, &val);
    }
    if (flags & 2) {
        data = (unsigned char *)read_page_string(data, buf, &len);
    }
    if (flags & 4) {
        data = (unsigned char *)read_s16_le(data, &val);
    }
    return data;
}

char *parse_tag_skip_byte(char *cursor)
{
    return cursor + 2;
}

char *parse_tag_paragraph(PageNode **list, char *src)
{
    src++;
    append_page_spaced_break(list, *src);
    return src + 1;
}
