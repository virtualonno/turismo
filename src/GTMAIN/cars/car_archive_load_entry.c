/* Loads entry index of the configured car archive into dst (allocated when dst is 0). */
#include "../gtmain_internal.h"
#include "cd/cd_decls.h"

unsigned char *car_archive_load_entry(int index, unsigned char *dst, unsigned int max_size)
{
    return archive_read_entry(g_gtmain_car_loader_file_id, g_gtmain_car_loader_entry_id, g_gtmain_car_loader_offset, index, dst, max_size);
}
