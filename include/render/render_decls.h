#ifndef GT_RENDER_DECLS_H
#define GT_RENDER_DECLS_H

/* A model's levels of detail, nearest first: each level's switch distance
   (squared once, when its model set loads) and its model. */
typedef struct {
    int dist;
    void *model;
} ModelLod;
typedef struct {
    unsigned short count;
    ModelLod lods[1];
} ModelLodTable;
struct CarPreviewPose;
struct SkyMeshScratch;

extern void model_square_lod_dists(ModelLodTable *table);
extern void spin_object_draw(struct CarPreviewPose *obj, int ot, int x, int y, int a4, int a5, int a6, unsigned short a7, int a8, unsigned short a9, int a10, int a11, int a12);
extern void draw_sky_backdrop(struct SkyMeshScratch *ctx_in);


extern int select_lod(ModelLodTable *tbl, int *pos, int fov_scale);

#endif
