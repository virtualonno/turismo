#include "car_file_config.h"
#include "car_model_load.h"
#include "gt_crt.h"
#include "heap.h"
#include "gtmenu_internal.h"

/* Loads each distinct car of the slot list from car.file: its texture (entry 2n) goes to VRAM
 * with one CLUT per slot colour, its model (entry 2n+1) to a buffer the slots share. */

extern int car_file_base;

int car_assign_asset_slots(CarModelLoadEntry *slots, int count, int *ids, int *tags, int *id_count, int *tag_count);

int load_car_slots(CarModelLoadEntry *slots, int count, void **bufs, void *tex_buf)
{
    int ids[count];
    int tags[count];
    const unsigned short *cluts = g_gtmenu_car_file_cluts;
    const unsigned short *tpages = g_gtmenu_car_file_tpages;
    int id_count;
    int tag_count;
    int *sorted;
    int ret;

    ret = car_assign_asset_slots(slots, count, ids, tags, &id_count, &tag_count);
    if (ret != 0) {
        return ret;
    }

    sorted = (int *)__builtin_alloca(id_count * sizeof(int));
    {
        int i;
        int j;

        for (i = 0; i < id_count; i++) {
            int val = ids[i];
            for (j = 0; j < i; j++) {
                int cur = sorted[j];
                if (val < cur) {
                    sorted[j] = val;
                    val = cur;
                }
            }
            sorted[i] = val;
        }

        for (i = 0; i < id_count; i++) {
            int id = sorted[i];
            int index = id + car_file_base;
            CarTexture *tex = car_file_load_entry(index * 2, tex_buf, 0);
            int tpage = -1;
            struct ModelSet *model;

            for (j = 0; j < count; j++) {
                if (id == slots[j].id) {
                    int clut;
                    if (tpage < 0) {
                        tpage = tpages[slots[j].tex_idx];
                        car_tex_upload_image(tex, tpage);
                    }
                    slots[j].tex_idx = tpage;
                    slots[j].blk1 = tex->header.blk1;
                    slots[j].blk0 = tex->header.blk0;
                    clut = cluts[slots[j].pal_idx];
                    car_tex_upload_clut(tex, clut, slots[j].color);
                    slots[j].pal_idx = clut;
                }
            }

            if (tex_buf == 0) {
                heap_free(tex);
            }
            if (bufs != 0) {
                model = bufs[i];
            } else {
                model = 0;
            }
            model = car_file_load_entry(index * 2 + 1, model, 0);
            for (j = 0; j < count; j++) {
                if (id == slots[j].id) {
                    slots[j].model_ptr = model;
                }
            }
            car_model_relocate_gtmenu(model, tpage);
        }
    }
    return ret;
}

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

void *archive_read_header(char *path, int *out_lba, void *buf, unsigned int size);

void car_file_open(int buf, int size)
{
    g_gtmenu_car_file_arc_hdr = (int)archive_read_header(g_gtmenu_car_file_path, (int *)g_gtmenu_car_file_arc_lba, (void *)buf, size);
}
