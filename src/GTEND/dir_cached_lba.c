#include "gt_crt.h"
#include "gtend_internal.h"


int dir_cached_lba(char *path)
{
    if (strcmp(g_gtend_iso_cached_path, path) == 0 || (*path == 0 && dir_root_buf != 0)) {
        return dir_lba;
    }
    dir_path_next = g_gtend_iso_cached_path + 1;
    crt_strcpy(g_gtend_iso_cached_path, path);
    return -1;
}
