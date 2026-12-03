#include "gtmain_internal.h"
#include "tex_table.h"

void tex_table_init(int slot_table)
{
    g_gtmain_tex_slot_array_ptr = slot_table;
    g_gtmain_tex_slot_count = 0;
}

int tex_table_byte_size(int resource)
{
    int count;

    count = *(int *)resource;
    return (count << 1) + count << 3;
}

extern char *g_gtmain_tex_slot_array_ptr;

int tex_slot_clut_ptr(int slot_index)
{
    return ((slot_index << 1) + slot_index << 3) + (int)g_gtmain_tex_slot_array_ptr + 0x10;
}


int tex_slot_tpage_ptr(int slot_idx)
{
    return ((slot_idx << 1) + slot_idx << 3) + (int)g_gtmain_tex_slot_array_ptr + 0x12;
}

/* The u coordinate of a loaded texture's image. */


int tex_slot_u(int slot)
{
    return ((struct TexSlot *)g_gtmain_tex_slot_array_ptr)[slot].u;
}

/* The v coordinate of a loaded texture's image. */


int tex_slot_v(int slot)
{
    return ((struct TexSlot *)g_gtmain_tex_slot_array_ptr)[slot].v;
}
