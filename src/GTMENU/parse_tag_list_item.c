#include "page_break.h"
#include "gtmenu_internal.h"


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

int parse_tag_skip_byte(int cursor)
{
    return cursor + 2;
}

char *parse_tag_paragraph(void *list, char *src)
{
    src++;
    append_page_spaced_break(list, *src);
    return src + 1;
}
