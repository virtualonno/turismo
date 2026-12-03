#include "gt_crt.h"
#include "car_file_config.h"
#include "gtmenu_internal.h"
/* The disc path of the car archive, looked up under the resource key "car.file". */

int car_file_path(void)
{
    return crt_getenv((int)"car.file");
}

/* Configuration for the car.file loader. */

extern short g_gtmenu_car_file_tpage_limit;
extern short g_gtmenu_car_file_clut_limit;

void configure_car_file(char *path, const unsigned short *tpages,
                        const unsigned short *cluts, int tpage_limit,
                        unsigned short clut_limit)
{
    g_gtmenu_car_file_path = path;
    g_gtmenu_car_file_tpages = tpages;
    g_gtmenu_car_file_cluts = cluts;
    g_gtmenu_car_file_tpage_limit = tpage_limit;
    g_gtmenu_car_file_clut_limit = clut_limit;
}

/* Opens car.file: reads its header into buf and records the header and the file's sector. */

void *cd_open_archive_header(char *path, int *lba, void *buf, unsigned int size);

void car_file_open(int buf, int size)
{
    g_gtmenu_car_file_arc_hdr = (int)cd_open_archive_header(g_gtmenu_car_file_path, (int *)g_gtmenu_car_file_arc_lba, (void *)buf, size);
}
