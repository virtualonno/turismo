#include "camera_view.h"
#include "sky_model.h"
#include "gtmain_internal.h"

/* Splits the sky backdrop's screen box by a line: which corners lie on its positive side,
   and where the line cuts each edge it crosses. */

/* The box's corners, 0 (x0,y0), 1 (x1,y0), 2 (x0,y1) and 3 (x1,y1), measured for the line test,
   and the screen points draw_sky_backdrop builds its polygons from: the four corners, then
   the cuts on edges 0-2, 0-1, 1-3 and 2-3. */
typedef struct {
    short x0;
    short y0;
    short x1;
    short y1;
    short vert[8][2];
} ClipQuad;

typedef struct ClipBox {
    short x;
    short y;
    char before_size_padding[14];
    short w;
    short h;
    char before_quad_padding[14];
    ClipQuad quad;
} ClipBox;

/* Returns the corners on the line's positive side, one bit each; a cut point is written for
   each edge whose two corners lie on opposite sides. */
int clip_box_plane_2d(ClipBox *box, Plane2D *pl)
{
    ClipQuad *quad = &box->quad;
    int nx = pl->nx;
    short px0 = (nx * quad->x0) >> 12;
    short px1 = (nx * quad->x1) >> 12;
    int ny = pl->ny;
    short py1 = (ny * quad->y1) >> 12;
    short py0 = (ny * quad->y0) >> 12;
    int mask = 0;
    short d0, d1, d2, d3;
    short d = pl->d;

    d0 = d + (short)(px0 + py0);
    if (d0 >= 0) {
        mask |= 0x01;
        mask ^= 0x30;
    }
    d1 = d + (short)(px1 + py0);
    if (d1 >= 0) {
        mask |= 0x02;
        mask ^= 0x60;
    }
    d2 = d + (short)(px0 + py1);
    if (d2 >= 0) {
        mask |= 0x04;
        mask ^= 0x90;
    }
    d3 = d + (short)(px1 + py1);
    if (d3 >= 0) {
        mask |= 0x08;
        mask ^= 0xc0;
    }
    if (mask & 0x10) {
        quad->vert[4][1] = box->y - (box->h * d0) / (d2 - d0);
    }
    if (mask & 0x20) {
        quad->vert[5][0] = box->x - (box->w * d0) / (d1 - d0);
    }
    if (mask & 0x40) {
        quad->vert[6][1] = box->y - (box->h * d1) / (d3 - d1);
    }
    if (mask & 0x80) {
        quad->vert[7][0] = box->x - (box->w * d2) / (d3 - d2);
    }
    return mask & 0xf;
}

void gte_set_translation(int *ctx, const int *v)
{
    int a, b;

    if (v == 0) {
        __asm__ volatile ("ctc2 $0, $5");
        __asm__ volatile ("ctc2 $0, $6");
        __asm__ volatile ("ctc2 $0, $7");
    } else {
        const volatile int *tr = v;
        int tx = tr[0];
        int ty = tr[1];
        __asm__ volatile ("ctc2 %0, $5" : : "r"(tx));
        tx = tr[2];
        __asm__ volatile ("ctc2 %0, $6" : : "r"(ty));
        __asm__ volatile (".set noreorder\n\tctc2 %0, $7\n\t.set reorder" : : "r"(tx));
    }
    __asm__ volatile ("cfc2 %0, $5" : "=r"(a));
    __asm__ volatile ("cfc2 %0, $6" : "=r"(b));
    ctx[21] = a;
    __asm__ volatile ("cfc2 %0, $7" : "=r"(a));
    ctx[22] = b;
    ctx[23] = a;
}

/* Loads a model matrix into the GTE with its Y row negated, and keeps the
 * negated rotation in the render context's model matrix at 0x60. */

void gte_set_rot_neg_y(unsigned int *mat);
void set_mv_matrix_neg_y(RenderCtx *ctx, int m)
{
    int w0;
    int w1;
    int w2;
    int w3;
    int w4;

    gte_set_rot_neg_y(m);
    __asm__ volatile ("cfc2 %0, $0" : "=r"(w0));
    __asm__ volatile ("cfc2 %0, $1" : "=r"(w1));
    ctx->mv_mat[0] = w0;
    __asm__ volatile ("cfc2 %0, $2" : "=r"(w2));
    ctx->mv_mat[1] = w1;
    __asm__ volatile ("cfc2 %0, $3" : "=r"(w3));
    ctx->mv_mat[2] = w2;
    __asm__ volatile ("cfc2 %0, $4" : "=r"(w4));
    ctx->mv_mat[3] = w3;
    ctx->mv_mat[4] = w4;
}
