#include "gtmenu_internal.h"
#include "page_table.h"

char *parse_tag_th(char *p)
{
    if (*p++ & 0x80) {
        append_page_cell((PageCell *)g_gtmenu_page_cell_cursor);
    } else {
        PageCell *obj = new_page_cell();
        obj->flags |= 0x8000;
        p = (char *)read_page_cell((unsigned char *)p, obj);
    }
    return p;
}
