#include "gtmenu_internal.h"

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

int parse_tag_dl(int cursor)
{
    int tag;

    tag = *(char *)cursor;
    cursor = cursor + 1;
    if ((tag & 0x80) == 0) {
        ++cursor;
    }
    return cursor;
}

/* Skips a FONT tag: its tag byte and the 16-bit value after it. */

int parse_tag_font(void *doc, char *p)
{
    int value;

    return read_s16_le(p + 1, &value);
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

unsigned char *parse_tag_frameset(int unused, unsigned char *p)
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
