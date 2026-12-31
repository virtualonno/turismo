#ifndef GT_MATH_DECLS_H
#define GT_MATH_DECLS_H

typedef struct CurveTable {
    unsigned short n;
    signed char ext_lo;
    signed char ext_hi;
    short *x;
    short *y;
} CurveTable;
typedef struct LinearCurve {
    unsigned short count;
    char extrap_lo;
    char extrap_hi;
    int *xs;
    int *ys;
} LinearCurve;

short curve_table_lookup(CurveTable *curve, short x);
extern char k_gtmain_carinf_filename[12];
extern short gt_sin_tbl[];
extern void *k_gtmain_exec_stack_top;
extern unsigned short k_gtmenu_grayscale_clut16[16];
extern short k_gtmenu_identity_rot_mat[10];
extern int g_gtos_iso_cached_file_lba;
/* A piecewise-linear curve of count points evaluated by curve_eval_i32 / eval_engine_curve. */
extern LinearCurve g_gtmain_aero_drag_curve;
extern void set_rot_matrix_neg_y(unsigned int *m);
extern int vec3_lerp_q12(int *dst, int *a, int *b, int t);


int fixed_sqrt(unsigned int value, int fraction);
void gte_load_clip_planes(unsigned int *ctx);

extern short k_asin_q12_table[];
extern short k_atan_q12_table[];
extern signed char k_atan2_octant_xor[];
extern short k_atan2_octant_offset[];
extern short k_cos_from_sin_q12_table[];

#endif
