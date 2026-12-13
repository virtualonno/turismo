#include "gt_crt.h"
#include "car_model_load.h"
#include "race_entry.h"
#include "gtmain_internal.h"

extern const char *k_gtmain_license_demo_id_table[];
extern const unsigned short k_gtmain_car_vram_tex_slots[];
extern const unsigned short k_gtmain_car_vram_clut_coords[];

int load_car_models(CarModelLoadEntry *entries, int count, void **bufs, void *tex_stage_buf);

#if defined(VERSION_US) || defined(VERSION_EU)
#define SCRATCH_SIZE 0x5000
#else
#define SCRATCH_SIZE 0x4000
#endif
static inline void clear_entries(void)
{
    crt_memset(g_gtmain_race_entries, 0, 6 * sizeof(CarModelLoadEntry));
}

#if defined(VERSION_US) || defined(VERSION_EU)
const char k_gtmain_license_ia_demo_id[8] = "lplin";
const char k_gtmain_license_a_demo_id[8] = "lplan";
const char k_gtmain_license_b_demo_id[8] = "lplbn";
#endif

void load_trophy_models(void)
{
    int logo;
    int model;
    CarModelLoadEntry *entries;
    void *buffers[6];
    int file;
    char *scratch;
    char *next;

    scratch = g_gtmain_race_prim_pool_0;
    logo = find_car_index_by_code((int)"0logn");
    model = find_car_index_by_code((int)k_gtmain_license_demo_id_table[*(unsigned char *)&g_gtmain_active_series_or_license_class]);
    clear_entries();
    entries = (CarModelLoadEntry *)((char *)g_gtmain_race_entries + logo - logo);
    entries[1].color = 2;
    entries[2].color = 1;
    entries[0].id = logo;
    entries[1].id = logo;
    entries[2].id = logo;
    entries[3].id = model;
    entries[0].color = 0;
    entries[3].color = 0;
    buffers[0] = g_gtmain_car_staging_buf_1;
    buffers[1] = g_gtmain_car_staging_buf_2;
    file = get_car_file();
    set_car_loader(file, (unsigned short *)&k_gtmain_car_vram_tex_slots[1], (unsigned short *)&k_gtmain_car_vram_clut_coords[1], 2, 4);
    set_car_model_bank(0);
    next = scratch + SCRATCH_SIZE;
    load_car_archive_header((int)scratch, SCRATCH_SIZE);
    load_car_models(entries, 4, buffers, next);
}
