#include "gtmain_internal.h"

#if defined(VERSION_US) || defined(VERSION_EU)
#include <sys/types.h>
#include <stdio.h>
int course_code_by_index(int);
int course_name_by_index(int);
#endif
#include "archive.h"
#include "course_data.h"
#include "course_line.h"
struct TexList;
extern int g_gtmain_loaded_course_idx;
extern char g_gtmain_car_param_db_buf[];
void course_set_pointers(CourseData *data);
void course_lines_init(CourseLineTbl *tbl);
void *archive_read_header(char *path, int *out_lba, void *buf, unsigned int size);
int archive_read_entry(char *, ArchiveHeader *, int, int, void *, unsigned int);

typedef struct {
    int words[4];
} CourseHeader;

typedef struct {
    int words[3];
} CourseSection;

typedef struct {
    CourseSection first;
    CourseSection second;
} CourseEntry;

typedef struct {
    CourseHeader header;
    CourseEntry entries[1];
} CourseTable;

typedef struct {
    CourseHeader header;
    CourseSection second;
    CourseSection first;
} CourseLoad;

void load_course(int index)
{
    int offset;
    CourseLoad load;
    CourseLoad *desc;
    int file;
    CourseTable *table;
    int resource;

    if (g_gtmain_loaded_course_idx != index) {
        g_gtmain_loaded_course_idx = index;
        desc = &load;
        reset_loaded_cars();
#if defined(VERSION_US) || defined(VERSION_EU)
        printf("Loading: %d(%s) - %s\n", index, (char *)course_code_by_index(index), (char *)course_name_by_index(index));
#endif
        file = course_archive_path();
        table = (CourseTable *)archive_read_header((char *)file, &offset, g_gtmain_race_prim_pool_0, 0x1000);
        desc->header = table->header;
        desc->second = *(CourseSection *)((unsigned)table
            + (((index << 2) + (index << 1)) << 2)
            + sizeof(CourseHeader) + sizeof(CourseSection));
        desc->first = *(CourseSection *)((((index << 1) + index) << 3)
            + (unsigned)table + sizeof(CourseHeader));
        resource = archive_read_entry((char *)file, (ArchiveHeader *)desc, offset, 1, g_gtmain_car_param_db_buf, 0);
        tex_table_init((int)__builtin_alloca(tex_table_byte_size(resource)));
        tex_table_load_tims((struct TexList *)resource);
        course_set_pointers((CourseData *)archive_read_entry((char *)file, (ArchiveHeader *)desc, offset, 0, g_gtmain_car_param_db_buf, 0));
        course_lines_init((CourseLineTbl *)g_gtmain_course_ai_lines_ptr);
    }
}
