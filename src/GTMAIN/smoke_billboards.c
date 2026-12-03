#include "gt_crt.h"
#include "gt_render.h"
#include "gtmain_internal.h"

void clear_smoke_particles(void)
{
    crt_memset((int)g_gtmain_flare_alloc_bitmap, 0, 0x10);
}

void update_smoke_particles(void)
{
    typedef struct {
        char pad[16];
        int value;
        int before_phase_padding;
        unsigned short phase;
        unsigned short step;
        unsigned short decrement;
        unsigned short remaining;
    } Entry;

    Entry *entry;
    int i, j, bits;
    int amount;
    unsigned short phase, step, decrement, remaining;

    entry = ((Entry *)g_gtmain_flare_pool);
    i = 0;
    do {
        bits = ((int *)g_gtmain_flare_alloc_bitmap)[i >> 5];
        j = 0;
        do {
            if ((bits >> j & 1) != 0) {
                amount = entry->value;
                phase = entry->phase;
                step = entry->step;
                decrement = entry->decrement;
                entry->value = amount + 0x444;
                remaining = entry->remaining;
                entry->phase = phase + step;
                entry->remaining = remaining - decrement;
                if ((short)(remaining - decrement) < 0) {
                    bits &= ~(1 << j);
                }
            }
            ++j;
            ++entry;
        } while (j < 32);
        ((int *)g_gtmain_flare_alloc_bitmap)[i >> 5] = bits;
        i += 32;
    } while (i < 128);
}

char *alloc_smoke_particle(void)
{
    int base, bit;
    if (frame_rate_mode < 2) {
        return 0;
    }
    for (base = 0; base < 128; base += 32) {
        int mask = g_gtmain_flare_alloc_bitmap[base >> 5];
        for (bit = 0; bit < 32; bit++) {
            if (((mask >> bit) & 1) == 0) {
                g_gtmain_flare_alloc_bitmap[base >> 5] = mask | (1 << bit);
                return g_gtmain_flare_pool + ((base + bit) << 5);
            }
        }
    }
    return 0;
}

struct SmokeParticleInitState {
    int f0;
    int f4;
    int f8;
    int pad[3];
    short f18;
    short f1a;
    short f1c;
    short f1e;
};

void init_smoke_particle(struct SmokeParticleInitState *particle)
{
    int c0;
    int c1;
    crt_memset(particle, 0, 32);
    c0 = 0x7fc00080;
    c1 = 0x0026008f;
    particle->f8 = 0x0f8f0f80;
    particle->f18 = 16;
    particle->f1a = 17;
    particle->f1e = 4095;
    particle->f0 = c0;
    particle->f4 = c1;
    particle->f1c = 137;
}

#define GTE_LOAD_V0_XY_Z(xy, z) { \
    __asm__ volatile (".set noreorder\n\tmtc2 %0, $0" : : "r"(xy)); \
    __asm__ volatile ("mtc2 %0, $1\n\t.set reorder" : : "r"(z)); \
}

#define LINK_PRIM_TAG(ot, p) { \
    unsigned int _ot_next; \
    unsigned int _sh = (unsigned int)(p) << 8; \
    __asm__ volatile ("lwl %0, 2(%1)" : "=r"(_ot_next) : "r"(ot)); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(_sh), "r"(ot) : "memory"); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(_ot_next), "r"(p) : "memory"); \
}

struct Flare {
    unsigned int uv0, uv1, uv2;
    int x, y, z;
    short dqa;
    short pad1a, pad1c;
    unsigned short shade;
};

struct FlarePrim {
    unsigned int tag;
    unsigned char r, g, b, code;
    short x0, y0;
    unsigned int uv0;
    short x1, y1;
    unsigned int uv1;
    short x2, y2;
    unsigned int uv2;
    short x3, y3;
    unsigned int uv3;
};

struct SmokeParticleCamera {
    char pad[0x78];
    int x, y, z;
    char before_matrix_padding[0x1c];
    int matrix[8];
};

void set_rot_matrix_neg_y(int *);

void draw_smoke_particles(void)
{
    struct Flare *f;
    struct FlarePrim *p;
    unsigned int *ot;
    int mask;
    int i, j;
    int dx, dy, dz;
    int a, b, c, t;
    int m, u;
    int lzc, bits, shift, flag, size, sz, sx, sy, z, dqa, shade;
    unsigned int w0, w1, w2;
    unsigned int *slot;

    __asm__ volatile ("ctc2 %0, $5" : : "r"(0));
    __asm__ volatile ("ctc2 %0, $6" : : "r"(0));
    __asm__ volatile ("ctc2 %0, $7" : : "r"(0));
    set_rot_matrix_neg_y(((struct SmokeParticleCamera *)g_gtmain_active_camera_ptr)->matrix);
    __asm__ volatile ("ctc2 %0, $28" : : "r"(0));
    f = (struct Flare *)g_gtmain_flare_pool;
    p = (struct FlarePrim *)g_gpu_pkt_ptr;
    ot = (unsigned int *)g_gtmain_ot_cur_prio5_world;
    for (i = 0; i < 128; i += 32) {
        mask = g_gtmain_flare_alloc_bitmap[i >> 5];
        for (j = 0; j < 32; j++, f++) {
            if (!((mask >> j) & 1))
                continue;
            dx = f->x;
            dy = f->y;
            dz = f->z;
            dx -= ((struct SmokeParticleCamera *)g_gtmain_active_camera_ptr)->x;
            dy -= ((struct SmokeParticleCamera *)g_gtmain_active_camera_ptr)->y;
            dz -= ((struct SmokeParticleCamera *)g_gtmain_active_camera_ptr)->z;
            a = dx < 0 ? -dx : dx;
            b = dy < 0 ? -dy : dy;
            c = dz < 0 ? -dz : dz;
            if (a < b) { t = a; a = b; b = t; }
            if (a < c) { t = a; a = c; c = t; }
            if (b < c) { t = b; b = c; c = t; }
            t = a + (b >> 1) + (c >> 2);
            if (t > 0x3fffff)
                continue;
            dqa = f->dqa;
            m = dx < 0 ? -dx : dx;
            u = dy < 0 ? -dy : dy;
            m |= u;
            u = dz < 0 ? -dz : dz;
            m |= u;
            __asm__ volatile ("mtc2 %0, $30" : : "r"(m));
            __asm__ volatile ("nop; nop; mfc2 %0, $31" : "=r"(lzc));
            bits = 31 - lzc;
            shift = 0;
            if (bits >= 13) {
                shift = bits - 12;
                dx >>= shift;
                dy >>= shift;
                dz >>= shift;
            }
            __asm__ volatile ("ctc2 %0, $27" : : "r"(dqa));
            GTE_LOAD_V0_XY_Z((dx & 0xffff) | (dy << 16), dz);
            GTE_RTPS();
            w0 = f->uv0;
            w1 = f->uv1;
            w2 = f->uv2;
            __asm__ volatile ("cfc2 %0, $31" : "=r"(flag));
            __asm__ volatile ("mfc2 %0, $14" : "=r"(sx));
            if (flag < 0)
                continue;
            __asm__ volatile ("mfc2 %0, $24" : "=r"(size));
            __asm__ volatile ("mfc2 %0, $19" : "=r"(sz));
            size >>= shift + 8;
            if (size >= 256)
                continue;
            sy = sx >> 16;
            sx = (short)sx;
            z = (sz << shift) >> 13;
            if (z >= 4096)
                z = 4095;
            slot = &ot[z];
            shade = (short)f->shade >> 7;
            p->tag = 0x09000000;
            p->code = 0x2e;
            p->uv0 = w0;
            p->uv1 = w1;
            p->uv2 = w2;
            p->r = shade;
            p->g = shade;
            p->b = shade;
            __asm__ volatile ("swl %0, 37(%1)" : : "r"(w2), "r"(p) : "memory");
            p->x0 = sx - size;
            p->y0 = sy - size;
            p->x1 = sx + size;
            p->y1 = sy - size;
            p->x2 = sx - size;
            p->y2 = sy + size;
            p->x3 = sx + size;
            p->y3 = sy + size;
            LINK_PRIM_TAG(slot, p);
            p++;
        }
    }
    g_gpu_pkt_ptr = (unsigned int *)p;
}
#undef GTE_LOAD_V0_XY_Z
#undef LINK_PRIM_TAG

typedef struct {
    unsigned int w0;
    unsigned int w4;
    unsigned int w8;
    unsigned int rgb;
    unsigned int uv0;
    unsigned int uv1;
    unsigned int uv2;
} BillboardPolyUV;

typedef struct BillboardPolyCtx {
    char lead_padding[40];
    unsigned short ot_shift;
    char pad2a[184 - 42];
    BillboardVec v[4];
    char after_vertices_padding[866 - 216];
    short f866;
    unsigned short f868;
    char before_fog_lut_padding[920 - 870];
    unsigned short *fog_lut;
    unsigned int *ot;
    BillboardPkt *pkt;
} BillboardPolyCtx;

void *draw_billboard_polys(BillboardPolyCtx *ctx, void *poly_ptr, int count)
{
    BillboardPolyUV *poly = poly_ptr;
    BillboardVec *buf;
    BillboardPkt *pkt;
    unsigned int *ot;
    unsigned short *fog_lut;
    unsigned int ot_shift;

    buf = ctx->v;
    if (count == 0) {
        return poly;
    }
    {
        int a = ctx->f866 << 16;
        unsigned int b = ctx->f868;
        __asm__ volatile (".set push\n\t.set noreorder\n\tctc2 %0, $8\n\t.set pop" : : "r"(b));
        __asm__ volatile (".set push\n\t.set noreorder\n\tctc2 %0, $9\n\t.set pop" : : "r"(a));
        __asm__ volatile (".set push\n\t.set noreorder\n\tctc2 %0, $10\n\tctc2 %0, $11\n\tctc2 %0, $12\n\t.set pop" : : "r"(0));
    }
    pkt = ctx->pkt;
    ot = ctx->ot;
    fog_lut = ctx->fog_lut;
    ot_shift = ctx->ot_shift;
    while (count-- != 0) {
        unsigned int w8;
        int x;
        int w4;
        int h, hy, flags, y, dx, rx, dy, lx, lz;
        int flag, sxy0, sz0, sz1, sz2, sz3;
        unsigned int *ot_e;

        w8 = poly->w8;
        x = poly->w0;
        __asm__ volatile ("mtc2 %0, $9" : : "r"(w8 & 0xffff));
        h = w8 >> 16;
        *(unsigned int *)buf = x;
        __asm__ volatile ("nop; nop; c2 0x4be012");
        x = buf[0].x;
        y = buf[0].y;
        w4 = poly->w4;
        flags = w4 >> 16;
        __asm__ volatile ("mfc2 %0, $9" : "=r"(dx));
        __asm__ volatile ("mfc2 %0, $10" : "=r"(dy));
        lx = x - dx;
        hy = y + h;
        lz = w4 + dy;
        buf[0].x = lx;
        buf[0].y = hy;
        buf[0].z = lz;
        __asm__ volatile (".set push\n\t.set noreorder\n\tlwc2 $0, 0(%0)\n\t.set pop" : : "r"(buf));
        __asm__ volatile (".set push\n\t.set noreorder\n\tlwc2 $1, 4(%0)\n\t.set pop" : : "r"(buf));
        /* Signed trapping add/sub inside the GTE vertex load delay window. */
        __asm__ volatile ("add %0, %1, %2" : "=r"(rx) : "r"(x), "0"(dx));
        __asm__ volatile ("sub %0, %1, %2" : "=r"(w4) : "0"(w4), "r"(dy));
        __asm__ volatile ("nop; nop; c2 0x180001");
        __asm__ volatile ("lwc2 $6, %0" : : "m"(poly->rgb));
        buf[1].x = rx;
        buf[1].y = hy;
        buf[1].z = w4;
        buf[2].x = lx;
        buf[2].y = y;
        buf[2].z = lz;
        buf[3].x = rx;
        buf[3].y = y;
        buf[3].z = w4;
        __asm__ volatile ("cfc2 %0, $31" : "=r"(flag));
        __asm__ volatile ("swc2 $14, %0" : "=m"(pkt->xy0));
        __asm__ volatile ("mfc2 %0, $14" : "=r"(sxy0));
        __asm__ volatile ("mfc2 %0, $19" : "=r"(sz0));
        __asm__ volatile (".set push\n\t.set noreorder\n\tlwc2 $0, 8(%0)\n\t.set pop" : : "r"(buf));
        __asm__ volatile (".set push\n\t.set noreorder\n\tlwc2 $1, 12(%0)\n\t.set pop" : : "r"(buf));
        __asm__ volatile (".set push\n\t.set noreorder\n\tlwc2 $2, 16(%0)\n\t.set pop" : : "r"(buf));
        __asm__ volatile (".set push\n\t.set noreorder\n\tlwc2 $3, 20(%0)\n\t.set pop" : : "r"(buf));
        __asm__ volatile (".set push\n\t.set noreorder\n\tlwc2 $4, 24(%0)\n\t.set pop" : : "r"(buf));
        __asm__ volatile (".set push\n\t.set noreorder\n\tlwc2 $5, 28(%0)\n\t.set pop" : : "r"(buf));
        __asm__ volatile (".set push\n\t.set noreorder\n\tnop; nop; nop; nop; c2 0x280030\n\t.set pop");
        if (flag >= 0) {
            unsigned int uv0 = poly->uv0;
            unsigned int uv1 = poly->uv1;
            unsigned int uv2 = poly->uv2;
            pkt->uv0 = uv0;
            pkt->uv1 = uv1;
            pkt->uv2 = uv2;
            __asm__ volatile ("swl %0, 37(%1)" : : "r"(uv2), "r"(pkt) : "memory");
            __asm__ volatile ("cfc2 %0, $31" : "=r"(flag));
            __asm__ volatile ("mfc2 %0, $17" : "=r"(sz1));
            __asm__ volatile ("mfc2 %0, $18" : "=r"(sz2));
            __asm__ volatile ("mfc2 %0, $19" : "=r"(sz3));
            if (flag >= 0) {
                unsigned int tag, ot_next;
                sz0 = (sz0 + sz1 + sz2 + sz3) >> 2;
                sz0 <<= ot_shift;
                sz0 >>= 13;
                if (sz0 >= 4096) {
                    sz0 = 4095;
                }
                if (flags & 1) {
                    flag = 0;
                } else {
                    flag = fog_lut[sz0];
                }
                tag = (unsigned int)sz0 << 2;
                ot_e = (unsigned int *)((char *)ot + tag);
                __asm__ volatile ("swc2 $12, %0" : "=m"(pkt->xy1));
                __asm__ volatile ("swc2 $13, %0" : "=m"(pkt->xy2));
                __asm__ volatile ("swc2 $14, %0" : "=m"(pkt->xy3));
                __asm__ volatile ("mfc2 %0, $12" : "=r"(sz2));
                __asm__ volatile ("mfc2 %0, $13" : "=r"(sz3));
                __asm__ volatile ("mfc2 %0, $14" : "=r"(sz0));
                __asm__ volatile ("mtc2 %0, $8" : : "r"(flag));
                tag = 0x09000000;
                pkt->tag = tag;
                __asm__ volatile ("nop; nop; c2 0x780010");
                ot_next = sxy0 & sz2; ot_next &= sz3; ot_next &= sz0; ot_next &= 0x80008000; if (ot_next == 0) {
                    unsigned int sh;
                    sh = (unsigned int)pkt << 8;
                    __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(ot_e));
                    __asm__ volatile ("swl %0, 2(%1)" : : "r"(sh), "r"(ot_e) : "memory");
                    __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(pkt) : "memory");
                    __asm__ volatile ("swc2 $22, %0" : "=m"(pkt->rgb));
                    pkt++;
                }
            }
        }
        poly++;
    }
    ctx->pkt = pkt;
    return poly;
}
