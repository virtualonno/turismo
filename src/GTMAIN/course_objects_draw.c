#include <inline_c.h>
#include "gte_inline.h"
#include "course_data.h"
#include "camera_view.h"
#include "vector_math.h"
#include "gtmain_internal.h"
#include "model_lod.h"
#include "scene_mesh_draw.h"
#include "gtmain_active_camera_ptr.h"


struct Mesh {
    int verts;
    int polys;
    char pad_0[56];
    unsigned short billboard_count;
    unsigned short flare_count;
    short min[3];
    unsigned char pad_5[2];
    short max[3];
    unsigned char pad_6[2];
    short shift;
};

struct LodLevel {
    int dist;
    struct Mesh *mesh;
};

struct Lod {
    int count;
    struct LodLevel levels[1];
};

struct ModelTable {
    int count;
    struct Lod *lods[1];
};

struct SceneObject {
    short rx, ry, rz;
    short model;
    short scale[3];
    short size;
    Vec3i pos;
};

struct ObjectList {
    int count;
    struct SceneObject objects[1];
};

typedef struct Matrix {
    short m[3][3];
    int t[3];
} Matrix;

typedef struct DrawContext {
    CameraView *camera;
    char pad_1[36];
    short shift;
    short scaleShift;
    int eye[3];
    short localEye[4];
    Matrix light;
    Matrix draw;
    char pad_2[56];
    short box[8][4];
    int rel[3];
    short srel[4];
    Matrix inverse;
    char pad_3[564];
    short depth;
    short sinHalf, cosHalf;
    unsigned char pad_7[2];
    Vec3i pos;
    char pad_4[8];
    short world[3][3];
    unsigned char pad_8[2];
    struct Mesh *mesh;
    int mesh_verts;
    char *workspace;
    int data;
    unsigned int *primitive;
    int mesh_polys;
} DrawContext;

struct SceneMeshRenderCtx;
struct SceneMeshClippedCtx;
CourseMesh *draw_scene_mesh(struct SceneMeshRenderCtx *ctx, CourseMesh *mesh);
CourseMesh *draw_scene_mesh_clipped(struct SceneMeshClippedCtx *ctx, CourseMesh *mesh);
struct BillboardPolyCtx;
void *draw_billboard_polys(struct BillboardPolyCtx *ctx, void *poly_ptr, int count);
void draw_object_light_flares(void *ctx, void *flares, int count);
void gte_set_rot_neg_y(void *mat);
void gte_load_clip_planes(unsigned int *ctx);
unsigned int frustum_cull_points(FrustumView *view, FrustumPoint *pts, int count);
void matrix_mul(void *dst, void *lhs, void *rhs);
void matrix_scale_vec(MATRIX *dst, MATRIX *src, SVECTOR *scale);
int select_lod(ModelLodTable *tbl, int *pos, int fov_scale);
void matrix_scale(short *dst, int *src, int scale);
void matrix_mul_svec(SVECTOR *out, const MATRIX *matrix, const SVECTOR *in);

#define WRITE_CTC2(n,x) __asm__ volatile ("ctc2 %0,$" #n : : "r"(x))

/* Selects object LOD by FOV-scaled distance, shifts world deltas into GTE 16-bit range, frustum-culls the AABB, and dispatches mesh, billboards, and flares. */
static void draw_course_object_list(DrawContext *ctx, void *arg)
{
    struct ObjectList *list = arg;
    struct SceneObject *obj = list->objects;
    int i = 0;
    int count = list->count;

    short *obj_mat;
    Matrix *light;
    Matrix *draw;
    short *world;
    Matrix *inverse;

    if (i < count) {
        DrawContext *r = ctx;
        obj_mat = &ctx->world[0][0];
        do {
            struct Lod *lod;
            struct Mesh *mesh;
            int dx, dy, dz;
            int magnitude, component, lzc;
            int scale;
            int n;
            int a, sh, m, minShift;
            int clip;
            int minx, miny, minz, maxx, maxy, maxz;

            light = &r->light;
            draw = &r->draw;
            world = &ctx->world[0][0];
            ctx->pos = obj->pos;
            rotation_from_yxz(obj_mat, obj->ry, obj->rx, obj->rz);
            matrix_scale_vec(obj_mat, obj_mat, obj->scale);
            {
                int x = ctx->pos.x, y = ctx->pos.y;
                int ex = ctx->eye[0], ey = ctx->eye[1];
                int size;
                CameraView *cam;
                dx = x - ex;
                dy = y - ey;
                lod = g_gtmain_course_data_ptr->models->lods[obj->model];
                size = obj->size;
                cam = ctx->camera;
                dz = ctx->pos.z - ctx->eye[2];
                ctx->rel[0] = dx;
                ctx->rel[1] = dy;
                ctx->rel[2] = dz;
                scale = size << 4;
                n = select_lod(lod, ctx->rel, (long long)scale * cam->scale_sq >> 12);
            }
            if (n != -1) {
                mesh = lod->levels[n].mesh;
                __asm__ volatile ("mtc2 %1, $30; nop; nop; mfc2 %0, $31" : "=r"(magnitude) : "r"(scale));
                a = 31 - magnitude;
                magnitude = dx;
                if (dx < 0) magnitude = -dx;
                component = dy;
                if (dy < 0) component = -dy;
                magnitude |= component;
                component = dz;
                if (dz < 0) component = -dz;
                magnitude |= component;
                __asm__ volatile ("mtc2 %1, $30; nop; nop; mfc2 %0, $31" : "=r"(lzc) : "r"(magnitude));
                sh = mesh->shift;
                sh += a;
                sh -= 16;
                m = 31 - lzc;
                if (m < sh) m = sh;
                minShift = sh;
                sh = m - sh;
                m -= 12;
                if (m < 0) m = 0;
                dx >>= m;
                dy >>= m;
                dz >>= m;
                a -= 12;
                r->shift = m;
                r->scaleShift = sh;
                r->srel[0] = dx;
                r->srel[1] = dy;
                r->srel[2] = dz;
                ctx->depth = 20 - sh - minShift;
                if (a > 0) {
                    scale >>= a;
                } else if (a < 0) {
                    scale <<= -a;
                }
                gte_set_rot_neg_y(light);
                __asm__ volatile ("lwc2 $0, 260(%0)" : : "r"(r));
                __asm__ volatile ("lwc2 $1, 264(%0)" : : "r"(r));
                GTE_RTV0();
                __asm__ volatile ("swc2 $9, 84(%0)" : : "r"(r) : "memory");
                __asm__ volatile ("swc2 $10, 88(%0)" : : "r"(r) : "memory");
                __asm__ volatile ("swc2 $11, 92(%0)" : : "r"(r) : "memory");
                {
                    int tx, ty;
                    volatile int *tr = r->light.t;
                    tx = tr[0]; ty = tr[1]; WRITE_CTC2(5, tx);
                    tx = tr[2]; WRITE_CTC2(6, ty); WRITE_CTC2(7, tx);
                }
                matrix_mul(draw, light, world);
                matrix_scale(draw, draw, (short)scale);
                matrix_shift_right(draw, draw, sh);
                set_mv_matrix_neg_y((RenderCtx *)r, draw);
                gte_load_clip_planes(r);
                minx = mesh->min[0];
                miny = mesh->min[1];
                minz = mesh->min[2];
                maxx = mesh->max[0];
                maxy = mesh->max[1];
                maxz = mesh->max[2];
                r->box[0][0] = minx; r->box[0][1] = miny; r->box[0][2] = minz;
                r->box[1][0] = maxx; r->box[1][1] = miny; r->box[1][2] = minz;
                r->box[2][0] = minx; r->box[2][1] = maxy; r->box[2][2] = minz;
                r->box[3][0] = maxx; r->box[3][1] = maxy; r->box[3][2] = minz;
                r->box[4][0] = minx; r->box[4][1] = miny; r->box[4][2] = maxz;
                r->box[5][0] = maxx; r->box[5][1] = miny; r->box[5][2] = maxz;
                r->box[6][0] = minx; r->box[6][1] = maxy; r->box[6][2] = maxz;
                r->box[7][0] = maxx; r->box[7][1] = maxy; r->box[7][2] = maxz;
                clip = frustum_cull_points(r, r->box, 8);
                if ((clip & 0x1f) == 0) {
                    inverse = &r->inverse;
                    matrix_transpose(inverse, world);
                    matrix_scale(inverse, inverse, (short)-scale);
                    matrix_mul_svec(r->localEye, inverse, r->srel);
                    GTE_LOAD_MAT5((const int *)r->draw.m, 0, 1, 2, 3, 4);
                    ctx->mesh = mesh;
                    ctx->mesh_verts = mesh->verts;
                    ctx->mesh_polys = mesh->polys;
                    if (((clip >> 16) & 0x3f) == 0) {
                        mesh = (struct Mesh *)draw_scene_mesh((struct SceneMeshRenderCtx *)ctx, (CourseMesh *)mesh);
                    } else {
                        mesh = (struct Mesh *)draw_scene_mesh_clipped((struct SceneMeshClippedCtx *)ctx, (CourseMesh *)mesh);
                    }
                    draw_object_light_flares(ctx, draw_billboard_polys(ctx, ctx->mesh_polys, mesh->billboard_count), mesh->flare_count);
                }
            }
            obj++;
        } while (++i < count);
    }
}

void draw_course_objects(void *scratch, unsigned int mask)
{
    DrawContext *ctx = scratch;
    int data = g_gtmain_ot_cur_prio5_world;
    unsigned int *primitive = g_gpu_pkt_ptr;
    struct GtmainActiveCameraPtr *view = (struct GtmainActiveCameraPtr *)g_gtmain_active_camera_ptr;
    int i;
    /* kept: retail binary allocates 8 B untouched stack slot in the 40-byte frame. */
    char unused[8];

    ctx->workspace = g_gtmain_course_fog_lut;
    ctx->data = data;
    ctx->primitive = primitive;
    ctx->sinHalf = (short)((unsigned short *)gt_sin_tbl)[view->angle & 0xfff] / 2;
    ctx->cosHalf = (short)((unsigned short *)gt_cos_tbl)[view->angle & 0xfff] / 2;
    for (i = 0; i < 32; ++i) {
        if (mask & 1)
            draw_course_object_list(ctx, g_gtmain_course_data_ptr->objects[i]);
        mask >>= 1;
    }
    draw_course_object_list(ctx, g_gtmain_course_data_ptr->objects[32]);
    g_gpu_pkt_ptr = ctx->primitive;
}

static int k_gtmain_scene_bucket_strides[8] = { 12, 12, 20, 24, 24, 24, 32, 36 };

typedef struct {
    int base;
    int tab[8];
    int a;
    int b;
    unsigned short n;
    unsigned char pad_9[2];
    unsigned short count[8];
    unsigned short na;
    unsigned short nb;
} Pool;

void *course_mesh_pool_relocate(void *q)
{
    Pool *p = q;
    int i;

    q = (void *)((int)q + 88);
    p->base = (int)q;
    q = (void *)(p->base + p->n * 8);
    for (i = 0; i < 8; i++) {
        ((Pool *)((char *)p + (i << 2)))->tab[0] = (int)q;
        q = (void *)(p->count[i] * k_gtmain_scene_bucket_strides[i] + (int)q);
    }
    p->a = (int)q;
    q = (void *)(p->a + p->na * 28);
    p->b = (int)q;
    return (void *)(p->nb * 20 + (int)q);
}
