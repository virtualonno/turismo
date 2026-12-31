#include "gt_config.h"
#include "../gtmain_internal.h"
#include "../gtmain_domain_decls.h"
#include "course/loaded_course_reset.h"
#include <sys/types.h>
#include <stdio.h>
#include "cd/cd_decls.h"
#include "cd/paired_archive.h"
#include "../course_data.h"
#include "../course_line.h"

#if GT_LOCALE_WEST
#endif
struct TexList;

void load_course(int index)
{
    int offset;
    ArchivePairLoad load;
    ArchivePairLoad *desc;
    int file;
    PairedArchive *table;
    int resource;

    if (g_gtmain_loaded_course_idx != index) {
        g_gtmain_loaded_course_idx = index;
        desc = &load;
        reset_loaded_cars();
#if GT_LOCALE_WEST
        printf("Loading: %d(%s) - %s\n", index, (char *)course_code_by_index(index), (char *)course_name_by_index(index));
#endif
        file = course_archive_path();
        table = (PairedArchive *)archive_read_header((char *)file, &offset, g_gtmain_race_prim_pool_0, 0x1000);
        archive_select_pair(desc, table, index);
        resource = (int)archive_read_entry((char *)file, (ArchiveHeader *)desc, offset, 1, g_gtmain_car_param_db_buf, 0);
        tex_table_init((int)__builtin_alloca(tex_table_byte_size(resource)));
        tex_table_load_tims((struct TexList *)resource);
        course_set_pointers((CourseData *)archive_read_entry((char *)file, (ArchiveHeader *)desc, offset, 0, g_gtmain_car_param_db_buf, 0));
        course_lines_init((CourseLineTbl *)g_gtmain_course_ai_lines_ptr);
    }
}
