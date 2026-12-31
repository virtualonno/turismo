/* Sets the car archive the car loader reads, the VRAM slots its texture pages and CLUTs go to, and
   how many of each car_assign_asset_slots may hand out. */
#include "../gtmain_internal.h"

void set_car_loader(char *file, unsigned short *tex_slots, unsigned short *pal_slots, int tex_limit, unsigned short pal_limit)
{
    g_gtmain_car_loader_file_id = file;
    g_gtmain_car_loader_tex_slots = tex_slots;
    g_gtmain_car_loader_pal_slots = pal_slots;
    g_gtmain_car_loader_tex_limit = tex_limit;
    g_gtmain_car_loader_pal_limit = pal_limit;
}
