/* Load a course's sky model from sky.file: the table entry for the index names an image
   section and a model section. */
#include "cd/cd_decls.h"
#include "cd/paired_archive.h"
#include "../gtmain_internal.h"
#include "../sky_model.h"
#include "../gtmain_domain_decls.h"
#include "../gtmain_data_externs.h"


void load_sky(int index)
{
    int offset;
    ArchivePairLoad load;
    ArchivePairLoad *desc;
    int file;
    PairedArchive *table;
    int resource;

    if (loaded_sky != index) {
        loaded_sky = index;
        desc = &load;
        file = find_sky_or_music_file();
        table = (PairedArchive *)g_gtmain_race_prim_pool_0;
        table = (PairedArchive *)archive_read_header((char *)file, &offset, table, 0x1000);
        archive_select_pair(desc, table, index);
        resource = (int)archive_read_entry((char *)file, (ArchiveHeader *)desc, offset, 1, g_gtmain_race_prim_pool_0, 0);
        tex_table_init((int)__builtin_alloca(tex_table_byte_size(resource)));
        tex_table_load_tims((struct TexList *)resource);
        init_sky_model((SkyModel *)archive_read_entry((char *)file, (ArchiveHeader *)desc, offset, 0, g_gtmain_jp_sky_resource_buf, 0));
    }
}
