#include "gtmenu_internal.h"

enum {
    TAG_BR_CLEAR_NONE = 0,
    TAG_BR_CLEAR_LEFT = 1,
    TAG_BR_CLEAR_RIGHT = 2
};

unsigned char *parse_tag_br(void *list, unsigned char *src)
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
