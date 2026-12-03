#include "heap.h"
#include "gtmenu_internal.h"


unsigned char *parse_tag_anchor(int doc, unsigned char *p)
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
