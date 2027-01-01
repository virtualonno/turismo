#ifndef GTMAIN_TEX_TABLE_H
#define GTMAIN_TEX_TABLE_H

/* A TIM loaded by tex_table_load_tims: its name in the list, the CLUT and texture page it was
   uploaded to, and its image's top-left corner in texture coordinates. */
struct TexSlot {
    char name[16];
    unsigned short clut;
    unsigned short tpage;
    short u, v;
};

struct TexEntry {
    char name[16];
    int offset;
};

struct TexList {
    unsigned int count;
    struct TexEntry entries[1];
};

static __inline__ char *tex_entry_name(struct TexEntry *e)
{
    return e->name;
}

#endif
