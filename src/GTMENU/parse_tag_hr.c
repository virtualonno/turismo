#include "page_node.h"
/* Parses an HR tag into a page box. Its flag byte: 1 sets box flag 0x1000000, 8 a height follows,
   2 a width follows, 4 a width in percent of the line follows. */

extern short g_gtmenu_page_hr_default_height;
extern unsigned char g_gtmenu_page_line_margins[];
unsigned char *read_s16_le(unsigned char *p, short *value);

char *parse_tag_hr(int doc, unsigned char *p)
{
    int flags = 0;
    short left = ((short *)g_gtmenu_page_line_margins)[0];
    short right = ((short *)g_gtmenu_page_line_margins)[1];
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

unsigned char *read_page_string(unsigned char *src, char *dst, unsigned short *len_out);

char *parse_tag_img(int doc, unsigned char *p)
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
