#ifndef GT_RENDER_H
#define GT_RENDER_H

#include "gte_inline.h"

#define GT_RENDER_STR_(x)  #x
#define GT_RENDER_XSTR_(x) GT_RENDER_STR_(x)

/* Links primitive p into ordering-table entry ot through the low 24 bits of
 * both aligned PS1 tag words, preserving each tag's length byte. Three
 * separate statements let adjacent packet setup interleave with the load.
 * Both ot and p must be stable, word-aligned pointers (p is evaluated twice). */
#define ADD_PRIM(ot, p) do { \
    unsigned int _tmp; \
    unsigned int _sh = (unsigned int)(p) << 8; \
    __asm__ volatile ("lwl %0, 2(%1)" : "=r"(_tmp) : "r"(ot)); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(_sh), "r"(ot) : "memory"); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(_tmp), "r"(p) : "memory"); \
} while (0)

#define GTE_SWC2(reg, mem) __asm__ ("swc2 $" GT_RENDER_XSTR_(reg) ", %0" : "=m"(mem))
#define GTE_SWC2_V(reg, mem) __asm__ volatile ("swc2 $" GT_RENDER_XSTR_(reg) ", %0" : "=m"(mem))
#define GTE_LWC2(reg, mem) __asm__ volatile ("lwc2 $" GT_RENDER_XSTR_(reg) ", %0" : : "m"(mem))
#define GTE_MFC2(reg, dst) __asm__ volatile ("mfc2 %0, $" GT_RENDER_XSTR_(reg) : "=r"(dst))

/* Load the last two FIFO colors from memory, then seed both RGBC and
 * RGB0 with the first color and set the depth-cue factor. */
#define GTE_LD_GOURAUD_DP(c0, c1, c2, ir0) { \
    GTE_LWC2(21, c1); \
    GTE_LWC2(22, c2); \
    GTE_MTC2(6, c0); \
    GTE_MTC2(20, c0); \
    GTE_MTC2(8, ir0); \
}

#define GTE_MTC2_6(a, b, c, d, e, f) __asm__ volatile ( \
    ".set noreorder\n\t" \
    "mtc2 %0, $0\n\t" \
    "mtc2 %1, $1\n\t" \
    "mtc2 %2, $2\n\t" \
    "mtc2 %3, $3\n\t" \
    "mtc2 %4, $4\n\t" \
    "mtc2 %5, $5\n\t" \
    ".set reorder" \
    : : "r"(a), "r"(b), "r"(c), "r"(d), "r"(e), "r"(f))

#define GTE_LOAD_RGB_AND_OPZ(rgb_mem, opz) __asm__ volatile ( \
    ".set noreorder\n\t" \
    "lwc2 $6, %1\n\t" \
    "mfc2 %0, $24\n\t" \
    ".set reorder" \
    : "=r"(opz) : "m"(rgb_mem))

#define GTE_LOAD_V012(v0, v1, v2) __asm__ volatile ( \
    ".set noreorder\n\t" \
    "lwc2 $0, 0(%0)\n\t" \
    "lwc2 $1, 4(%0)\n\t" \
    "lwc2 $2, 0(%1)\n\t" \
    "lwc2 $3, 4(%1)\n\t" \
    "lwc2 $4, 0(%2)\n\t" \
    "lwc2 $5, 4(%2)\n\t" \
    ".set reorder" \
    : : "r"(v0), "r"(v1), "r"(v2) : "memory")

#define GTE_LOAD_V0(v) __asm__ volatile ( \
    ".set noreorder\n\t" \
    "lwc2 $0, 0(%0)\n\t" \
    "lwc2 $1, 4(%0)\n\t" \
    ".set reorder" \
    : : "r"(v) : "memory")

#define GTE_LOAD_V1(v) __asm__ volatile ( \
    ".set noreorder\n\t" \
    "lwc2 $2, 0(%0)\n\t" \
    "lwc2 $3, 4(%0)\n\t" \
    ".set reorder" \
    : : "r"(v) : "memory")

#define GTE_LOAD_V2(v) __asm__ volatile ( \
    ".set noreorder\n\t" \
    "lwc2 $4, 0(%0)\n\t" \
    "lwc2 $5, 4(%0)\n\t" \
    ".set reorder" \
    : : "r"(v) : "memory")

/* Split unaligned word load/store primitives used by polygon packet builders.
 * LWL_OFF / LWR_NEW start a register value (output-only); LWR_OFF merges the
 * low bytes into an existing register value produced by LWL_OFF. */
#define SWL_OFF(val, base, off) \
    __asm__ volatile ("swl %0, " GT_RENDER_XSTR_(off) "(%1)" : : "r"(val), "r"(base) : "memory")
#define LWL_OFF(dst, base, off) \
    __asm__ volatile ("lwl %0, " GT_RENDER_XSTR_(off) "(%1)" : "=r"(dst) : "r"(base))
#define LWR_OFF(dst, base, off) \
    __asm__ volatile ("lwr %0, " GT_RENDER_XSTR_(off) "(%1)" : "=r"(dst) : "r"(base), "0"(dst))
#define LWR_NEW(dst, base, off) \
    __asm__ volatile ("lwr %0, " GT_RENDER_XSTR_(off) "(%1)" : "=r"(dst) : "r"(base))

/* Load both high halves for the LWR merges with UVs: LWL puts the
 * low half (CLUT) on top, while a plain word load keeps the texture page. */
#define LOAD_SUBDIV_TEX(page, clut, word) do { \
    __asm__ volatile ("lwl %0, %1" : "=&r"(clut) : "m"(((const unsigned char *)&(word))[1])); \
    (page) = (word); \
} while (0)

struct GpuRgba {
    unsigned char c[4];
};

typedef struct {
    unsigned char addr[3];
    unsigned char len;
    unsigned int color;
    short x0, y0;
    short x1, y1;
} GpuLineF2;

struct E52 {
    char pad[40];
    unsigned short next;
    char tail_padding[10];
};

struct Obj {
    short rx, ry, rz, pad;
    int x, y, z;
};

typedef struct {
    int pos[3];
    int pad[2];
    short mat[10];
} ObjXform;

typedef struct {
    short x0;
    short y0;
    short x1;
    short y1;
    short cx;
    short cy;
    short dist;
    short margin_x;
    short margin_y;
    short before_pos_padding[51];
    int pos[3];
    int before_rot_padding[2];
    short rot[10];
    unsigned int cam_mat[5];
    int tail_padding;
} CamCfg;

typedef struct {
    int lead_padding[6];
    int ofx;
    int ofy;
    unsigned short dist;
    short after_proj_padding;
    char before_obj_padding[828];
    int obj_x;
    int obj_y;
    int obj_z;
    int pad36c[2];
    unsigned int obj_mat[5];
    unsigned int uv_clut_base;
    short flip_cull;
    short env_shift;
    unsigned int env_mask;
    unsigned int env_clut_tp;
    short gte_off_x;
    short gte_off_y;
    short env_fade;
    short pad39e;
    void *ot;
    void *pkt;
    unsigned short clut;
    unsigned short tpage;
} ScratchCtx;

struct PackedPointerTable {
    int count;
    unsigned short *ptrs[1];
};

struct PolyF4 {
    unsigned int tag;
    unsigned int rgb0;
    short x0, y0;
    short x1, y1;
    short x2, y2;
    short x3, y3;
};

struct Sprt {
    unsigned int tag;
    unsigned int rgb0;          /* colour; high byte the GPU code */
    unsigned int xy0;
    unsigned int uv0;
    unsigned int wh;
};

struct Sub {
    struct E52 items[64];
    char pad[8];
    short tbl[1024];
};

typedef struct Transmission {
    unsigned char drive_type;
    unsigned char pad_01;
    unsigned char num_gears;
    unsigned char rear_drive;
    int torque_split;
    unsigned short shift_down_base;
    unsigned short max_shift_rpm;
    unsigned short gear_shift_up[6];
    unsigned short gear_shift_down[6];
    int total_ratio[8];
    int speed_factor[8];
    short tire_radius[2];
    short inv_tire_radius[2];
    short tire_width_m[2];
    int inv_flywheel_inertia;
    short drivetrain_torque_scale;
    short peak_torque_limit;
    short wheel_inertia[2];
    int inv_inertia[8];
    short wheel_eff_mass[2];
} Transmission;

#endif /* GT_RENDER_H */
