#ifndef CAMERA_VIEW_H
#define CAMERA_VIEW_H

#include <sys/types.h>
#include <libgte.h>

/* A camera: its screen window and view volume (scale is dist / (w / 2), 4.12 fixed point),
 * the slopes of its window edges and its light matrices, packed as the GTE loads them. */
typedef struct CameraView {
    short x0;
    short y0;
    short x1;
    short y1;
    short cx;
    short cy;
    short dist;
    short margin_x;
    short margin_y;
    short w;
    short h;
    int scale;
    int scale_sq;
    int scale_log2;
    short edge_left;
    short edge_top;
    short edge_right;
    short edge_bottom;
    short corners[8];
    short clip_left;
    unsigned char pad_0[4];
    short clip_top;
    short clip_right;
    unsigned char pad_1[4];
    short clip_bottom;
    int light_mat[5];
    int color_mat[5];
    short near_z;
    short far_z;
} CameraView;

/* A 20-byte packed GTE 3x3 rotation matrix block (9 shorts + 2-byte pad). */
typedef struct {
    int word[5];
} CameraMatBlock;

/* Shared camera pose prefix: CameraView followed by position, Euler angles,
 * rotation matrix, and transposed/composed view matrix. */
typedef struct {
    CameraView view;
    int pos[3];
    SVECTOR angles;
    CameraMatBlock rot_mat;
    CameraMatBlock view_mat;
} CameraPose;

/* The head of a render context: the camera it was set from, that camera's window centre
 * (16.16), depth-cue mirrors, position and matrices, and the model matrix of the object being drawn. */
typedef struct {
    CameraView *camera;
    short w;
    short h;
    short near_z;
    short far_z;
    int far_r;
    int far_g;
    int far_b;
    int cx;
    int cy;
    short dist;
    short dqa;
    int dqb;
    short pos_shift;
    short mat_shift;
    int cam_pos[3];
    SVECTOR obj_cam;
    MATRIX cam_mat;
    int mv_mat[5];
    int light_mat[5];
    int color_mat[5];
} RenderCtx;

typedef struct {
    short nx0, ny0, nz0;
    short nx1, ny1, nz1;
    short nx2, ny2, nz2;
} FrustumPlaneNormals;

typedef struct FrustumPoint {
    int xy;
    int z;
} FrustumPoint;

typedef struct FrustumView {
    CameraView *camera;
    short w;
    short h;
    unsigned short near_z;
} FrustumView;

/* 16-byte polygon subdivision vertex stored in the 1 KiB PS1 scratchpad (0x1f800130..0x1f80035f). */
typedef struct ScratchSubdivVert {
    short flags;
    unsigned char u;
    unsigned char v;
    SVECTOR pos;
    unsigned int sxy;
} ScratchSubdivVert;

/* 48-byte clipping and subdivision header following RenderCtx in PS1 scratchpad (0x1f80009c..0x1f8000cb). */
typedef struct ScratchSubdivHead {
    unsigned int clip_rgb;
    unsigned int subdiv_rgb;
    unsigned int clip_tex;
    unsigned int *clip_ot;
    char *clip_pkt;
    char *subdiv_last;
    char *clip_pkt_out;
    int subdiv_thresh;
    unsigned short subdiv_max_depth;
    unsigned char subdiv_pad[6];
    signed char subdiv_idx[8];
} ScratchSubdivHead;


extern void camera_set_frustum(CameraView *view);
extern void camera_update_viewport_bounds(CameraView *cam);
extern void copy_camera(RenderCtx *ctx, CameraView *cam);
extern unsigned int frustum_cull_points(FrustumView *view, FrustumPoint *pts, int count);


void camera_build_frustum(CameraView *cam);
void camera_build_view_rotation(void *camera, void *basis);
extern void set_camera(RenderCtx *ctx, CameraPose *cam);
void set_depth_cue(RenderCtx *ctx, int far_color, int dqa, int dqb);

#endif
