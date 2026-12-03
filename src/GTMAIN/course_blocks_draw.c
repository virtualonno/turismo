#include <sys/types.h>
#include <libgte.h>
#include "gtmain_internal.h"
#include "gt_render.h"
#include "camera_view.h"
#include "race_font.h"

typedef struct {
    int xz[4][2];
    int y0;
    int y1;
} CourseBox;

typedef struct {
    int lead_padding[3];
    int flags;
    char before_box_padding[0x44 - 0x10];
    CourseBox box[2];       /* 0x44, 0x6c */
    char before_vis_padding[0xa0 - 0x94];
    unsigned short *vis;
} CourseBlock;

typedef struct {
    int lead_padding[2];
    unsigned char *tex;
    CourseBlock *block[1];
} CourseData;

typedef struct {
    char before_frame_padding[0x20];
    unsigned short frame;
    char before_pos_padding[0x2c - 0x22];
    int x, y, z;
    char before_matrix_padding[0x40 - 0x38];
    MATRIX m;
    char before_corners_padding[0xb8 - 0x60];
    SVECTOR corner[8];
    char before_light_matrix_padding[0x360 - 0xf8];
    MATRIX lm;
    long lv[3];
    char pad38c[0x398 - 0x38c];
    short half_cam_sin;
    short half_cam_cos;
    int mode;
    char before_fog_lut_padding[0x3ac - 0x3a0];
    unsigned short *fog_lut;
    unsigned char *tex;
    unsigned int *ot;
    unsigned int *pkt;
} CourseCtx;

typedef struct {
    char before_angle_padding[0x86];
    unsigned short angle;
} CourseCar;

extern char g_gtmain_dbg_course_stats_flag;

void draw_course_block(void *ctx, CourseBlock *obj, int lod);
void draw_course_block_clipped(void *ctx_arg, CourseBlock *obj, int lod);
void draw_course_block_lod(void *ctx, void *block);
void font_printf(int ot, int x, int y, char *fmt, ...);
void font_set_face(int font);
void gte_load_matrix_neg_y(unsigned int *mat);
void gte_load_frustum_matrices(unsigned int *ctx);
unsigned int frustum_cull_points(FrustumView *view, FrustumPoint *pts, int count);

static inline int iabs(int v)
{
    return v < 0 ? -v : v;
}

static inline void pack_corner(CourseCtx *w, int k, int dx, int dz, int dy)
{
    int m, sh, n;

    int ay, az;
    m = dx < 0 ? -dx : dx;
    ay = dy < 0 ? -dy : dy;
    m |= ay;
    az = dz < 0 ? -dz : dz;
    sh = m | az;
    __asm__ volatile ("mtc2 %1, $30; nop; nop; mfc2 %0, $31" : "=r"(sh) : "r"(sh));
    sh = 19 - sh;
    n = -sh;
    if (sh < 0) {
        dx <<= n;
        dy <<= n;
        dz <<= n;
    } else {
        dx >>= sh;
        dy >>= sh;
        dz >>= sh;
    }
    w->corner[k].vx = dx;
    w->corner[k].vy = dy;
    w->corner[k].vz = dz;
}

static inline void fill_corners(CourseCtx *w, CourseBox *box)
{
    int k, px, pz, y0, y1, vx, vz, dy;

    px = w->x;
    pz = w->z;
    y0 = box->y0;
    y1 = box->y1;
    y0 -= w->y;
    y1 -= w->y;
    for (k = 0; k < 8; k++) {
        vx = box->xz[k & 3][0];
        vz = box->xz[k & 3][1];
        dy = !(k & 4) ? y0 : y1;
        pack_corner(w, k, vx - px, vz - pz, dy);
    }
}

int draw_course_blocks(CourseCtx *work, unsigned int *table, int drawMode)
{
    CourseBlock *list[3][64];
    CourseCtx *ctx;
    CourseBlock *blk;
    unsigned short *hdr, *vis;
    unsigned int r;
    int n0, n1, n2, mask, count, kind, e, c, i;
    int ox, oy, oz, w0, w1;

    unsigned int *ot = table;
    int mode = drawMode;
    CourseCtx *w = work;

    gte_set_translation(w, 0);
    gte_load_matrix_neg_y(&w->m);
    gte_load_frustum_matrices(w);
    w->pkt = g_gtmain_prim_alloc_ptr;
    w->ot = ot + 16;
    w->tex = ((CourseData *)g_gtmain_track_nodes_ptr)->tex;
    w->fog_lut = (unsigned short *)g_gtmain_course_fog_lut;
    w->half_cam_sin = (short)((unsigned short *)gt_sin_tbl)[((CourseCar *)g_gtmain_active_camera_ptr)->angle & 0xfff] / 2;
    w->half_cam_cos = (short)((unsigned short *)gt_sin_tbl)[(((CourseCar *)g_gtmain_active_camera_ptr)->angle & 0xfff) + 1024] / 2;
    w->mode = mode;
    n2 = 0;
    blk = ((CourseData *)g_gtmain_track_nodes_ptr)->block[g_gtmain_active_vis_block_idx];
    n1 = 0;
    hdr = blk->vis;
    n0 = 0;
    count = *hdr;
    mask = 0;
    vis = hdr + 1;
    ctx = w;
    for (i = 0; i < count; i++) {
        e = *vis;
        kind = e >> 14;
        e &= 0x3fff;
        blk = ((CourseData *)g_gtmain_track_nodes_ptr)->block[e];
        mask |= blk->flags;
        vis++;
        fill_corners(w, mode == 0 ? &blk->box[0] : &blk->box[1]);
        r = frustum_cull_points(w, w->corner, 8);
        {
            enum {
                BLOCK_CULL_INSIDE = 0,
                BLOCK_CULL_CLIPPED = 1,
                BLOCK_CULL_OUTSIDE = 2
            };
            if (r & 0x1f) {
                c = BLOCK_CULL_OUTSIDE;
            } else {
                unsigned int clip = r >> 16;
                clip &= 0x3f;
                c = clip != 0;
            }
            if (kind < 3) {
                switch (c) {
                case BLOCK_CULL_INSIDE:
                    if (n0 < 64) {
                        list[0][n0++] = blk;
                    }
                    break;
                case BLOCK_CULL_CLIPPED:
                    if (n1 < 64) {
                        list[1][n1++] = blk;
                    }
                    break;
                }
            } else {
                switch (c) {
                case BLOCK_CULL_INSIDE:
                case BLOCK_CULL_CLIPPED:
                    if (n2 < 64) {
                        list[2][n2++] = blk;
                    }
                    break;
                }
            }
        }
    }
    {
        int c0, c1, c2;
        int m00, m01, m02, m10, m11, m12;
        m00 = w->m.m[0][0];
        m01 = w->m.m[0][1];
        m02 = w->m.m[0][2];
        w->lm.m[0][0] = m00;
        /* kept: sched1 loop-note boundary separates first store from row-1 load */
        do {
            m10 = w->m.m[1][0];
            w->lm.m[0][2] = m01;
            w->lm.m[0][1] = m02;
        } while (0);
        w->lm.m[1][0] = -m10;
        /* kept: sched1 loop-note boundary groups row-1/row-2 halfword loads before word load */
        do {
            m11 = w->m.m[1][1];
            m12 = w->m.m[1][2];
            c0 = w->m.m[2][0];
        } while (0);
        m11 = -m11;
        m12 = -m12;
        w->lm.m[1][2] = m11;
        w->lm.m[1][1] = m12;
        /* kept: sched1 loop-note boundary groups matrix word-0 load with row-2 stores */
        do {
            w0 = ((int *)&w->m)[0];
            c1 = w->m.m[2][1];
            c2 = w->m.m[2][2];
            w->lm.m[2][0] = c0;
            w->lm.m[2][2] = c1;
            w->lm.m[2][1] = c2;
        } while (0);
        w1 = ((int *)&w->m)[1];
    }
    __asm__ volatile ("ctc2 %0, $8" : : "r"(w0));
    w0 = ((int *)&w->m)[2];
    __asm__ volatile ("ctc2 %0, $9" : : "r"(w1));
    w1 = ((int *)&w->m)[3];
    __asm__ volatile ("ctc2 %0, $10" : : "r"(w0));
    w0 = ((int *)&w->m)[4];
    __asm__ volatile ("ctc2 %0, $11" : : "r"(w1));
    __asm__ volatile ("ctc2 %0, $12" : : "r"(w0));
    {
        int x = w->x, y = w->y, z = w->z;
        int dx, dy, dz;
        ox = x & 0xfff00000;
        oy = y & 0xfff00000;
        oz = z & 0xfff00000;
        dx = (x - ox) >> 8;
        dy = (y - oy) >> 8;
        dz = (z - oz) >> 8;
        __asm__ volatile (".set push; .set noreorder; mtc2 %0, $0; mtc2 %1, $1; .set pop" : : "r"((dx & 0xffff) | (dy << 16)), "r"(dz));
    }
    w->lm.t[0] = ox;
    w->lm.t[1] = oy;
    __asm__ volatile ("nop; nop; c2 0x4a6012");
    w->lm.t[2] = oz;
    __asm__ volatile ("swc2 $9, %0" : "=m"(w->lv[0]));
    __asm__ volatile ("swc2 $10, %0" : "=m"(w->lv[1]));
    __asm__ volatile ("swc2 $11, %0" : "=m"(w->lv[2]));
    for (i = 0; i < n1; i++) {
        draw_course_block_clipped(w, list[1][i], mode);
    }
    for (i = 0; i < n0; i++) {
        draw_course_block(w, list[0][i], mode);
    }
    if (mode == 0) {
        if (replay_mode == 1 && ctx->frame >= 0x183) {
            for (i = 0; i < n2; i++) {
                draw_course_block(w, list[2][i], 0);
            }
        } else {
            for (i = 0; i < n2; i++) {
                draw_course_block_lod(w, list[2][i]);
            }
        }
    }
    g_gtmain_prim_alloc_ptr = w->pkt;
    if (g_gtmain_dbg_course_stats_flag) {
        font_set_face(RACE_FONT_6);
        font_printf(g_gtmain_ot_cur_prio2_hud, 16, mode == 0 ? 8 : 16, "V:%2d C:%2d L:%2d B:%2d M:%08X",
                      n0, n1, n2, count, mask);
    }
    return mask;
}

#define GTE_LOAD_IR12(ir1, ir2) __asm__ volatile ( \
    ".set noreorder\n\t" \
    "mtc2 %0, $9\n\t" \
    "mtc2 %1, $10\n\t" \
    ".set reorder" \
    : : "r"(ir1), "r"(ir2))

typedef struct {
    char lead_padding[0x30];
    int x;
    int y;
    int z;
    char pad3c[0xa4 - 0x3c];
    int *verts;
} CourseMap;


int interpolate_surface_height(CourseMap *map, int *poly, int *pos)
{
    int x, z, ybase, w0, w1, cx, cz, w, r, flags, y0;
    int dx, dz;
    int wx, wz;
    int dxA, dzA, dxB, dzB, den;
    char *verts;
    short *a, *b, *c, *p0, *p1, *p2, *p3;
    short ctr[3];
    long long num;

    wx = pos[0] - (map->x & ~0xfffff);
    x = wx >> 8;
    wz = pos[2] - (map->z & ~0xfffff);
    z = wz >> 8;
    ybase = map->y & ~0xfffff;
    w0 = poly[0];
    verts = (char *)map->verts;
    w1 = poly[1];
    if (!(w0 & 0x40000000)) {
        a = (short *)(verts + ((w0 & 0x1ff) << 3));
        b = (short *)(verts + ((w0 >> 6) & 0xff8));
        c = (short *)(verts + ((w0 >> 15) & 0xff8));
    } else {
        p0 = (short *)(verts + ((w0 & 0x1ff) << 3));
        p1 = (short *)(verts + ((w0 >> 6) & 0xff8));
        p2 = (short *)(verts + ((w0 >> 15) & 0xff8));
        p3 = (short *)(verts + ((w1 & 0x1ff) << 3));
        flags = 0;
        ctr[0] = cx = (p0[0] + p1[0] + p2[0] + p3[0]) / 4;
        ctr[1] = cz = (p0[1] + p1[1] + p2[1] + p3[1]) / 4;
        ctr[2] = (p0[2] + p1[2] + p2[2] + p3[2]) / 4;
        __asm__ volatile ("ctc2 %0, $0" : : "r"(x - cx));
        __asm__ volatile ("ctc2 %0, $2" : : "r"(z - cz));
        w = *(int *)p0;
        dz = w >> 16;
        w <<= 16;
        dx = w >> 16;
        w = dx - cx;
        __asm__ volatile ("mtc2 %0, $9" : : "r"(w));
        w = dz - cz;
        __asm__ volatile ("mtc2 %0, $10" : : "r"(w));
        GTE_OP0();
        w = *(int *)p1;
        dz = w >> 16;
        w <<= 16;
        dx = (w >> 16) - cx;
        dz -= cz;
        GTE_MFC2(27, w);
        if (w > 0)
            flags |= 1;
        GTE_LOAD_IR12(dx, dz);
        GTE_OP0();
        w = *(int *)p2;
        dz = w >> 16;
        w <<= 16;
        dx = (w >> 16) - cx;
        dz -= cz;
        GTE_MFC2(27, w);
        if (w > 0)
            flags |= 2;
        GTE_LOAD_IR12(dx, dz);
        GTE_OP0();
        w = *(int *)p3;
        dz = w >> 16;
        w <<= 16;
        dx = (w >> 16) - cx;
        dz -= cz;
        GTE_MFC2(27, w);
        if (w > 0)
            flags |= 4;
        GTE_LOAD_IR12(dx, dz);
        GTE_OP0();
        GTE_MFC2(27, w);
        if (w > 0)
            flags |= 8;

        c = ctr;
        switch (flags) {
        case 1: case 3: case 7:
            a = p3; b = p0;
            break;
        case 4: case 12: case 13:
            a = p1; b = p2;
            break;
        case 8: case 9: case 11:
            a = p2; b = p3;
            break;
        case 2: case 5: case 6: case 10: case 14:
            a = p0; b = p1;
            break;
        default:
            a = p0; b = p1;
            break;
        }
    }
    dzB = b[1] - c[1];
    x -= c[0];
    dxB = b[0] - c[0];
    z -= c[1];
    dxA = a[0] - c[0];
    y0 = c[2];
    dzA = a[1] - c[1];
    den = dxA * dzB - dzA * dxB;
    num = (long long)(a[2] - y0) * (dzB * x - dxB * z);
    num += (long long)(b[2] - y0) * (dxA * z - dzA * x);
    if (den == 0)
        r = 0;
    else
        r = (num << 8) / den;
    r += y0 << 8;
    return r + ybase;
}
