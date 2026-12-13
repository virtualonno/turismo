#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "car_model_load.h"
#include "car_file_config.h"
#include "car_model_render.h"
#include "model_lod.h"
#include "gtmenu_internal.h"

/* Load one entry of the configured car file's archive. */

void *archive_read_entry();

void *car_file_load_entry(int index, void *dst, int max_size)
{
    return archive_read_entry(g_gtmenu_car_file_path, g_gtmenu_car_file_arc_hdr, *(int *)g_gtmenu_car_file_arc_lba, index, dst, max_size);
}

/* Upload a car texture's 64x256 image to VRAM at its texture page. */

void car_tex_upload_image(unsigned char *tex, int tpage)
{
    RECT rect;

    rect.x = (tpage & 0xf) << 6;
    rect.y = tpage >> 4 << 8;
    rect.w = 0x40;
    rect.h = 0x100;
    DrawSync(0);
    LoadImage(&rect, (u_long *)((CarTexture *)tex)->image);
    DrawSync(0);
}

void car_tex_upload_clut(unsigned char *tex, int clut, int clut_index)
{
    RECT rect;

    rect.x = (clut & 0x3f) << 4;
    rect.y = clut >> 6;
    rect.w = 0x40;
    rect.h = 4;
    DrawSync(0);
    LoadImage(&rect, (u_long *)((CarTexture *)tex)->clut[clut_index]);
    DrawSync(0);
}

/* Car models: relocate a mesh's tables in place after loading, and set its textured primitives' page. */

/* A mesh's 80-byte header; its two tables of 8-byte entries and eight primitive lists follow it.
   Lists 4..7 hold textured primitives. */

typedef struct {
    void *table0;
    void *table1;
    char *prims[8];
    unsigned short table0_count;
    unsigned short table1_count;
    unsigned short prim_counts[8];
    char header_tail_padding[20];
} CarModelMesh;

typedef struct {
    unsigned int before_tpage_padding[5];
    unsigned int before_page_bits : 16;
    unsigned int page : 5;
    unsigned int after_page_bits : 11;
} CarModelPrim;

static const unsigned short k_gtmenu_model_prim_strides[8] = { 0x10, 0x10, 0x18, 0x1c, 0x1c, 0x1c, 0x24, 0x28 };

char *car_model_relocate_mesh(char *p)
{
    CarModelMesh *mesh = (CarModelMesh *)p;
    unsigned int count0, count1;
    int i;

    p += sizeof(CarModelMesh);
    count0 = mesh->table0_count;
    count1 = mesh->table1_count;
    mesh->table0 = p;
    p = (char *)mesh->table0 + count0 * 8;
    mesh->table1 = p;
    p = (char *)mesh->table1 + count1 * 8;
    for (i = 0; i < 8; i++) {
        /* base-plus-shift addressing preserves addu operand order into mesh->prims */
        ((CarModelMesh *)((char *)mesh + (i << 2)))->prims[0] = p;
        p += mesh->prim_counts[i] * k_gtmenu_model_prim_strides[i];
    }
    return p;
}

void car_model_patch_tpage(CarModelMesh *mesh, int page)
{
    int i;
    int j;
    int count;
    int stride;
    char *p;

    for (i = 0; i < 8; i++) {
        if ((i & 4) != 0) {
            /* base-plus-shift addressing preserves addu operand order into mesh->prims */
            p = ((CarModelMesh *)((char *)mesh + (i << 2)))->prims[0];
            count = mesh->prim_counts[i];
            stride = k_gtmenu_model_prim_strides[i];
            for (j = 0; j < count; j++) {
                ((CarModelPrim *)p)->page = page;
                p += stride;
            }
        }
    }
}

void model_square_lod_dists(ModelLodTable *table);
void car_model_relocate_gtmenu(void *base, int clut)
{
    struct ModelSet *set = (struct ModelSet *)base;
    int i;
    int count = set->count;
    char *p = (char *)base + (64 + count * 8);

    for (i = 0; i < count; i++) {
        set->entries[i].model = p;
        p = car_model_relocate_mesh(p);
    }
    model_square_lod_dists((int)&set->count);
    set->tail = p;
    model_relocate_wheel_data(p);
    for (i = 0; i < count; i++) {
        car_model_patch_tpage(set->entries[i].model, clut);
    }
}
