/* Load a course's sky model from sky.file: the table entry for the index names an image
   section and a model section. */
#include "gtmain_internal.h"
#include "sky_model.h"

extern int loaded_sky;
extern char g_gtmain_jp_sky_resource_buf[];
void init_sky_model(SkyModel *data);
void *archive_read_header(char *path, int *out_lba, void *buf, unsigned int size);
int archive_read_entry();

void load_sky(int index)
{
    int offset;
    SkyLoad load;
    SkyLoad *desc;
    int file;
    SkyTable *table;
    int resource;

    if (loaded_sky != index) {
        loaded_sky = index;
        desc = &load;
        file = find_sky_or_music_file();
        table = (SkyTable *)g_gtmain_race_prim_pool_0;
        table = (SkyTable *)archive_read_header(file, &offset, table, 0x1000);
        desc->header = table->header;
        desc->second = *(SkySection *)((unsigned)table
            + (((index << 2) + (index << 1)) << 2)
            + sizeof(SkyHeader) + sizeof(SkySection));
        desc->first = *(SkySection *)((((index << 1) + index) << 3)
            + (unsigned)table + sizeof(SkyHeader));
        resource = archive_read_entry(file, (int)desc, offset, 1, g_gtmain_race_prim_pool_0, 0);
        tex_table_init((int)__builtin_alloca(tex_table_byte_size(resource)));
        tex_table_load_tims(resource);
        init_sky_model(archive_read_entry(file, (int)desc, offset, 0, g_gtmain_jp_sky_resource_buf, 0));
    }
}
