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

#endif
