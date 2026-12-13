#ifndef CLIP_POLY_CTX_H
#define CLIP_POLY_CTX_H

typedef union {
    unsigned int w;
    struct {
        unsigned char r, g, b, code;
    } c;
} ClipColor;

typedef struct {
    union {
        struct {
            short x;
            short y;
            short z;
            short pad;
        } s;
        unsigned int w[2];
    } pos;
    unsigned int sxy;
    union {
        struct {
            unsigned short u;
            unsigned short v;
        } s;
        unsigned int w;
    } uv;
    ClipColor rgb;
    short dist[5];
    unsigned short outcode;
} FrustumClipVert;

typedef struct ClipPolyCtx {
    int before_near_z_padding[2];
    unsigned short near_z;
    unsigned short after_near_z_padding;
    int far_color[3];
    int before_geom_screen_padding[2];
    unsigned short geom_screen;
    unsigned short dqa;
    int dqb;
    int before_mv_tr_padding[11];
    int mv_tr[3];
    int mv_mat[5];
    int light_mat[5];
    int color_mat[5];
    ClipColor color;
    int pad_a0;
    unsigned short clut;
    unsigned short tpage;
    void *ot;
    unsigned char *pkt_start;
    unsigned char *pkt_head;
    unsigned char *pkt_end;
    short vert_count;
    unsigned short clip_or;
    short cross_budget;
    short pad_be;
    FrustumClipVert **list_in;
    FrustumClipVert **list_out;
    FrustumClipVert *vert_pool;
    FrustumClipVert *buf_a[15];
    FrustumClipVert *buf_b[15];
    FrustumClipVert verts[1];
} ClipPolyCtx;

int clip_poly_flat(ClipPolyCtx *ctx);
int clip_poly_ft(ClipPolyCtx *ctx);
int clip_poly_g(ClipPolyCtx *ctx);
int clip_poly_gt(ClipPolyCtx *ctx);

#endif
