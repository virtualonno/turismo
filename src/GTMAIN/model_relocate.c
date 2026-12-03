/* Relocates a loaded model's header: its counts become pointers to the vertex, normal and
 * primitive-group arrays that follow it, and the textured groups take one CLUT. */
#include "model.h"

/* Size of one primitive in each of the eight groups. */
static const unsigned short k_gtmain_model_prim_strides[8] = { 16, 16, 24, 28, 28, 28, 36, 40 };

static char *model_relocate_parts(char *p)
{
    struct Model *model = (struct Model *)p;
    unsigned int vert_count, normal_count;
    int i;

    p += sizeof(struct Model);
    vert_count = model->vert_count;
    normal_count = model->normal_count;
    model->verts = (SVECTOR *)p;
    p = (char *)(model->verts + vert_count);
    model->normals = (SVECTOR *)p;
    p = (char *)(model->normals + normal_count);
    for (i = 0; i < 8; i++) {
        /* base-plus-shift addressing preserves addu operand order into model->prims */
        ((struct Model *)((char *)model + (i << 2)))->prims[0] = p;
        p += model->prim_count[i] * k_gtmain_model_prim_strides[i];
    }
    return p;
}

/* Groups 4-7 are the textured ones. */
static void gtmain_model_set_clut(struct Model *model, unsigned int clut)
{
    int i;
    int j;
    int count;
    int stride;
    char *prim;

    for (i = 0; i < 8; i++) {
        if ((i & 4) != 0) {
            /* base-plus-shift addressing preserves addu operand order into model->prims */
            prim = ((struct Model *)((char *)model + (i << 2)))->prims[0];
            count = model->prim_count[i];
            stride = k_gtmain_model_prim_strides[i];
            for (j = 0; j < count; j++) {
                ((struct TexturedPrim *)prim)->clut = clut;
                prim += stride;
            }
        }
    }
}
asm("\t.globl\tmodel_set_clut\nmodel_set_clut = gtmain_model_set_clut\n");
asm("\t.globl\tmodel_relocate\nmodel_relocate = model_relocate_parts\n");
