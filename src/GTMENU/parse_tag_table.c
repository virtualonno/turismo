#include "page_table.h"
#include "gtmenu_internal.h"

extern char g_gtmenu_page_table_defaults[];
extern char g_gtmenu_page_active_table_node[];

struct MenuDefaults {
    unsigned short x;
    short y, z;
};

struct MenuEntry {
    char pad[28];
    short rows;
};

struct MenuLink {
    struct MenuEntry *entry;
};

struct MenuState {
    int flags;
    char pad[140];
    struct MenuLink *link;
    char pad_94[12];
    union {
        int word;
        unsigned short halves[2];
    } field_a0;
};

char *parse_tag_table(int doc, char *data)
{
    struct { struct MenuDefaults defaults; short w; } values;
    int command;
    struct MenuLink *link;
    unsigned char flags;
    struct MenuState *state;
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
    active_table = g_gtmenu_page_active_table_node;
    command = *data++;
    link = *(struct MenuLink **)active_table;
    if (command & 0x80) {
        link->entry->rows = ((struct MenuState *)(active_table - 144))->field_a0.halves[1];
        append_page_node(doc, link);
        ((struct MenuState *)(active_table - 144))->flags &= ~0x200;
    } else {
        flags = *data++;
        if (flags & 1) {
            data = (char *)read_s16_le(data, &values.defaults.x);
            if (values.defaults.x != 0) {
                ((struct MenuState *)g_gtmenu_page_parse_flags)->flags |= 0x800;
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
        state = (struct MenuState *)g_gtmenu_page_parse_flags;
        state->flags |= 0x200;
        state->field_a0.word = 0;
    }
    return data;
}
