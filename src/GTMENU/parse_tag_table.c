#include "page_table.h"
#include "page_node.h"
#include "gtmenu_internal.h"

extern char g_gtmenu_page_table_defaults[];

struct MenuDefaults {
    unsigned short x;
    short y, z;
};

struct PageTableEntry {
    char pad[28];
    short rows;
};

struct MenuLink {
    struct PageTableEntry *entry;
};

char *parse_tag_table(PageNode **doc, char *data)
{
    struct { struct MenuDefaults defaults; short w; } values;
    int command;
    struct MenuLink *link;
    unsigned char flags;
    PageParseState *state;
    unsigned short *def;
    unsigned short dx, dy, dz;
    char *active_table;

    def = (unsigned short *)g_gtmenu_page_table_defaults;
    dx = def[0];
    dy = def[1];
    dz = def[2];
    values.w = 0;
    values.defaults.x = dx;
    values.defaults.y = dy;
    values.defaults.z = dz;
    active_table = (char *)&g_gtmenu_page_active_table_node;
    command = *data++;
    link = *(struct MenuLink **)active_table;
    if (command & 0x80) {
        link->entry->rows = ((PageParseState *)(active_table - 144))->table_cursor.halves[1];
        append_page_node(doc, (PageNode *)link);
        ((PageParseState *)(active_table - 144))->flags &= ~0x200;
    } else {
        flags = *data++;
        if (flags & 1) {
            data = (char *)read_s16_le(data, &values.defaults.x);
            if (values.defaults.x != 0) {
                g_gtmenu_page_parse_flags.flags |= 0x800;
            }
        }
        if (flags & 2) {
            data = (char *)read_s16_le(data, &values.defaults.y);
        }
        if (flags & 4) {
            data = (char *)read_s16_le(data, &values.defaults.z);
        }
        if (flags & 8) {
            data = (char *)read_s16_le(data, &values.w);
        }
        begin_page_table((short)values.defaults.x, values.defaults.y, values.defaults.z, values.w);
        state = &g_gtmenu_page_parse_flags;
        state->flags |= 0x200;
        state->table_cursor.word = 0;
    }
    return data;
}
