#include "course_block_types.h"
#include "course_block_draw.h"

struct BillboardRenderCtx;
void *draw_course_billboards(struct BillboardRenderCtx *ctx, void *poly_ptr, int count);

/* Local COP2 hardware sequences (noreorder pairs preventing gas hazard nops). */
#define GTE_LD_RGB_DP(rgb_mem, dp) __asm__ volatile ( \
    ".set noreorder\n\t" \
    "lwc2 $6, %0\n\t" \
    "mtc2 %1, $8\n\t" \
    ".set reorder" \
    : : "m"(rgb_mem), "r"(dp))

#define GTE_MT_V0_READ_OPZ(v3_xy, v3_z, opz) __asm__ volatile ( \
    ".set noreorder\n\t" \
    "mtc2 %1, $0\n\t" \
    "mtc2 %2, $1\n\t" \
    "mfc2 %0, $24\n\t" \
    ".set reorder" \
    : "=r"(opz) : "r"(v3_xy), "r"(v3_z))

#define GTE_LD_RGB_READ_SZ3(rgb_mem, sz3) __asm__ volatile ( \
    ".set noreorder\n\t" \
    "lwc2 $6, %1\n\t" \
    "mfc2 %0, $19\n\t" \
    ".set reorder" \
    : "=r"(sz3) : "m"(rgb_mem))

#define COURSE_MTC2(reg, val) __asm__ volatile ("mtc2 %0, $" #reg : : "r"(val))

#define GTE_STORE_V012_POS(sv0, sv1, sv2) __asm__ volatile ( \
    "swc2 $0, %0\n\tswc2 $1, %1\n\t" \
    "swc2 $2, %2\n\tswc2 $3, %3\n\t" \
    "swc2 $4, %4\n\tswc2 $5, %5" \
    : "=m"((sv0).w.xy), "=m"((sv0).w.zp), \
      "=m"((sv1).w.xy), "=m"((sv1).w.zp), \
      "=m"((sv2).w.xy), "=m"((sv2).w.zp))

#define GTE_LOAD_SUBDIV_V012(vp) __asm__ volatile ( \
    ".set noreorder\n\t" \
    "lwc2 $0, 4(%0)\n\t" \
    "lwc2 $1, 8(%0)\n\t" \
    "lwc2 $2, 20(%0)\n\t" \
    "lwc2 $3, 24(%0)\n\t" \
    "lwc2 $4, 36(%0)\n\t" \
    "lwc2 $5, 40(%0)\n\t" \
    ".set reorder" \
    : : "r"(vp) : "memory")

#define GTE_LOAD_SUBDIV_V34(vp) __asm__ volatile ( \
    ".set noreorder\n\t" \
    "lwc2 $2, 52(%0)\n\t" \
    "lwc2 $3, 56(%0)\n\t" \
    "lwc2 $4, 68(%0)\n\t" \
    "lwc2 $5, 72(%0)\n\t" \
    ".set reorder" \
    : : "r"(vp) : "memory")

#define GTE_LOAD_2X2_MID012(ctx) { \
    __asm__ volatile (".set noreorder\n\tlwc2 $0, 388(%0)\n\tlwc2 $1, 392(%0)\n\tlwc2 $2, 404(%0)\n\t.set reorder" : : "r"(ctx) : "memory"); \
    __asm__ volatile (".set noreorder\n\tlwc2 $3, 408(%0)\n\tlwc2 $4, 420(%0)\n\tlwc2 $5, 424(%0)\n\t.set reorder" : : "r"(ctx) : "memory"); \
}

#define GTE_LOAD_2X2_MID34(ctx) { \
    __asm__ volatile (".set noreorder\n\tlwc2 $0, 436(%0)\n\tlwc2 $1, 440(%0)\n\t.set reorder" : : "r"(ctx) : "memory"); \
    __asm__ volatile (".set noreorder\n\tlwc2 $2, 372(%0)\n\tlwc2 $3, 376(%0)\n\t.set reorder" : : "r"(ctx) : "memory"); \
}

#define OT_LINK_CHAIN(ot_e, head, tail) { \
    unsigned int _h = (unsigned int)(head); \
    unsigned int *_sot = (ot_e); \
    void *_tail = (tail); \
    unsigned int _old; \
    _h <<= 8; \
    LWL_OFF(_old, _sot, 2); \
    SWL_OFF(_h, _sot, 2); \
    SWL_OFF(_old, _tail, 2); \
}

void draw_course_block(CourseBlockRenderCtx *ctx, CourseBlock *obj, int lod)
{
    /* Some scratch values still span polygon passes: splitting their live
     * ranges changes GCC 2.7.2 callee-saved register allocation. */
    void *cur_mesh;
    unsigned int fog_lut_or_mask;
    void *ot_or_tex_table;
    void *pass_ot_base;
    int prim_tag_word;
    void *cur_vert_or_ot;
    unsigned int cur_hdr_or_vert;
    void *pass_tex_table;
    void *poly;
    void *next_poly;
    unsigned int pass_uv1;
    unsigned int pass_cur_hdr_s;
    unsigned int current_header;
    int tri_ot_index;
    unsigned int pass_w1_cur_hdr;
    unsigned int pass_cur_hdr_slot;
    unsigned int pass_uv0_8;
    int pass_i6;
    int tri_no_fog;
    int pass_z2_i7;
    unsigned int pass_subdiv_p1_z2;
    unsigned int pass_prefetch_hdr;
    int untextured_tri_count;
    unsigned int pass_v3_0;
    unsigned int quad_v3_z;

    cur_mesh = &obj->main_mesh;
    if (lod != 0) {
        cur_mesh = obj->lod_mesh;
    }
    ctx->obj = obj;
    ctx->verts = ((CourseBlockMesh *)cur_mesh)->verts;
    setup_course_block_matrix((struct CourseBlockCam *)ctx, (struct CourseBlockTarget *)obj);
    poly = ((CourseBlockMesh *)cur_mesh)->polys;
    ctx->poly_ptr = poly;

    /* 1. POLY_F3 */
    {
        SVECTOR *verts;
        CoursePolyFlat *p;
        untextured_tri_count = ((CourseBlockMesh *)cur_mesh)->n_f3;
        p = (CoursePolyFlat *)poly;
        ctx->mesh = (CourseBlockMesh *)cur_mesh;
        if ((unsigned short)untextured_tri_count != 0) {
            unsigned int hdr;
            POLY_F3 *pkt;
            unsigned short *flut;
            int shift;
            unsigned int *ot;
            SVECTOR *vert0;
            SVECTOR *vert1;
            SVECTOR *vert2;
            hdr = p->hdr;
            pkt = (POLY_F3 *)ctx->pkt;
            verts = ctx->verts;
            ot = ctx->ot;
            shift = ctx->pos_shift;
            flut = ctx->fog_lut;
            vert0 = &verts[hdr & 0x1ff];
            vert1 = &verts[(hdr >> 9) & 0x1ff];
            vert2 = &verts[(hdr >> 18) & 0x1ff];
            if (untextured_tri_count != 0) {
                prim_tag_word = 0x04000000;
                do {
                    int z0;
                    int z1;

                    int opz;
                    GTE_LOAD_V012(vert1, vert0, vert2);
                    untextured_tri_count--;
                    current_header = hdr;
                    GTE_RTPT();
                    hdr = p[1].hdr;
                    pass_v3_0 = p->w1;
                    vert0 = &verts[hdr & 0x1ff];
                    vert1 = &verts[(hdr >> 9) & 0x1ff];
                    vert2 = &verts[(hdr >> 18) & 0x1ff];
                    GTE_MFC2(17, z0);
                    GTE_MFC2(18, z1);
                    GTE_MFC2(19, pass_subdiv_p1_z2);
                    tri_no_fog = 0x08000000;
                    tri_no_fog &= pass_v3_0;
                    GTE_NCLIP();
                    tri_ot_index = current_header >> 23;
                    if (z0 < z1) z0 = z1;
                    tri_ot_index &= 0x30;
                    if (z0 < (int)pass_subdiv_p1_z2) z0 = (int)pass_subdiv_p1_z2;
                    z0 >>= shift;
                    GTE_MFC2(24, opz);
                    if (z0 >= 4096) z0 = 4095;
                    {
                        int fog;
                        fog = opz & (int)current_header;
                        tri_ot_index += z0;
                        if (fog >= 0) {
                            unsigned int *ot_e;
                            fog = 0;
                            if (tri_no_fog == 0) {
                                fog = flut[z0];
                            }
                            GTE_LD_RGB_DP(p->rgb, fog);
                            ot_e = ot + tri_ot_index;
                            GTE_DPCS();
                            pkt->tag = prim_tag_word;
                            ADD_PRIM(ot_e, pkt);
                            GTE_SWC2_V(22, pkt->r0);
                            GTE_SWC2_V(12, pkt->x1);
                            GTE_SWC2_V(13, pkt->x0);
                            GTE_SWC2_V(14, pkt->x2);
                            pkt++;
                        }
                    }
                    p++;
                } while (untextured_tri_count != 0);
            }
            cur_mesh = ctx->mesh;
            ctx->pkt = pkt;
            ctx->poly_ptr = p;
        }
    }

    /* 2. POLY_F4 */
    {
        int f4_count;
        unsigned int vertex_byte_offset;
        CoursePolyFlat *p;
        f4_count = ((CourseBlockMesh *)cur_mesh)->n_f4;
        p = (CoursePolyFlat *)ctx->poly_ptr;
        ctx->mesh = (CourseBlockMesh *)cur_mesh;
        if ((unsigned short)f4_count != 0) {
            unsigned int f4_header;
            POLY_F4 *pkt;
            SVECTOR *verts;
            unsigned short *flut;
            int shift;
            unsigned int *ot;
            SVECTOR *vert1;
            SVECTOR *vert2;
            f4_header = p->hdr;
            pkt = (POLY_F4 *)ctx->pkt;
            verts = ctx->verts;
            ot = ctx->ot;
            shift = ctx->pos_shift;
            flut = ctx->fog_lut;
            vertex_byte_offset = (f4_header & 0x1ff) << 3; cur_hdr_or_vert = (unsigned int)((unsigned char *)verts + vertex_byte_offset);
            vert1 = &verts[(f4_header >> 9) & 0x1ff];
            vert2 = &verts[(f4_header >> 18) & 0x1ff];
            if (f4_count != 0) {
                unsigned int tag = 0x05000000;
                do {
                    int opz1;
                    int z0;
                    int z1;
                    int z3;
                    unsigned int nofog;
                    int opz2;
                    GTE_LOAD_V012(vert1, vert2, (SVECTOR *)cur_hdr_or_vert);
                    f4_count--;
                    pass_cur_hdr_s = f4_header;
                    GTE_RTPT();
                    pass_w1_cur_hdr = p->w1;
                    f4_header = p[1].hdr;
                    {
                        unsigned int *vert3 = (unsigned int *)&verts[pass_w1_cur_hdr & 0x1ff];
                        pass_v3_0 = vert3[0];
                        quad_v3_z = vert3[1];
                    }
                    GTE_NCLIP();
                    vertex_byte_offset = (f4_header & 0x1ff) << 3; cur_hdr_or_vert = (unsigned int)((unsigned char *)verts + vertex_byte_offset);
                    vert1 = &verts[(f4_header >> 9) & 0x1ff];
                    GTE_MT_V0_READ_OPZ(pass_v3_0, quad_v3_z, opz1);
                    GTE_SWC2_V(12, pkt->x1);
                    GTE_MFC2(17, z0);
                    GTE_MFC2(18, z1);
                    GTE_MFC2(19, pass_z2_i7);
                    opz1 = -opz1;
                    nofog = 0x08000000;
                    GTE_RTPS();
                    pass_i6 = pass_cur_hdr_s >> 23;
                    if (z0 < z1) z0 = z1;
                    pass_i6 &= 0x30;
                    if (z0 < pass_z2_i7) z0 = pass_z2_i7;
                    vert2 = &verts[(f4_header >> 18) & 0x1ff];
                    GTE_LD_RGB_READ_SZ3(p->rgb, z3);
                    {
                        int cull = (int)pass_cur_hdr_s & opz1;
                        opz1 = cull;
                    }
                    {
                        int cmp = z0 < z3;
                        GTE_NCLIP();
                        if (cmp) z0 = z3;
                        z0 >>= shift;
                    }
                    {
                        int lt = z0 < 4096;
                        nofog &= pass_w1_cur_hdr;
                        if (!lt) z0 = 4095;
                    }
                    {
                        int fog;
                        fog = 0;
                        if (nofog == 0) {
                            fog = flut[z0];
                        }
                        GTE_MFC2(24, opz2);
                        COURSE_MTC2(8, fog);
                    }
                    opz1 &= opz2;
                    pass_i6 += z0;
                    GTE_DPCS();
                    if (opz1 >= 0) {
                        unsigned int *ot_e;
                        pkt->tag = tag;
                        ot_e = ot + pass_i6;
                        GTE_SWC2_V(12, pkt->x3);
                        GTE_SWC2_V(13, pkt->x0);
                        GTE_SWC2_V(14, pkt->x2);
                        ADD_PRIM(ot_e, pkt);
                        GTE_SWC2_V(22, pkt->r0);
                        pkt++;
                    }
                    p++;
                } while (f4_count != 0);
            }
            cur_mesh = ctx->mesh;
            ctx->pkt = pkt;
            ctx->poly_ptr = p;
        }
    }

    {
        int pass_cull_s;
        unsigned int quad_vertex_and_flags;
    int g3_ft4_bias_cull;
    int pass_maxd_or_opz;
    unsigned int pass_next_hdr;
    /* 3. POLY_G3 */
    {
        int cull;
        unsigned int vertex_byte_offset;
        CoursePolyG3 *p;
        untextured_tri_count = ((CourseBlockMesh *)cur_mesh)->n_g3;
        p = (CoursePolyG3 *)ctx->poly_ptr;
        ctx->mesh = (CourseBlockMesh *)cur_mesh;
        if ((unsigned short)untextured_tri_count != 0) {
            POLY_G3 *pkt;
            SVECTOR *verts;
            unsigned short *flut;
            int shift;
            unsigned int *ot;
            SVECTOR *vert1;
            SVECTOR *vert2;
            pass_next_hdr = p->hdr;
            pkt = (POLY_G3 *)ctx->pkt;
            verts = ctx->verts;
            ot = ctx->ot;
            shift = ctx->pos_shift;
            flut = ctx->fog_lut;
            vertex_byte_offset = (pass_next_hdr & 0x1ff) << 3; cur_hdr_or_vert = (unsigned int)((unsigned char *)verts + vertex_byte_offset);
            vert1 = &verts[(pass_next_hdr >> 9) & 0x1ff];
            vert2 = &verts[(pass_next_hdr >> 18) & 0x1ff];
            if (untextured_tri_count != 0) {
                unsigned int tag = 0x06000000;
                do {
                    int z0;
                    int z1;
                    int z2;
                    int opz;
                    GTE_LOAD_V012(vert1, (SVECTOR *)cur_hdr_or_vert, vert2);
                    untextured_tri_count--;
                    pass_prefetch_hdr = pass_next_hdr;
                    GTE_RTPT();
                    pass_next_hdr = p[1].hdr;
                    pass_v3_0 = p->w1;
                    vertex_byte_offset = (pass_next_hdr & 0x1ff) << 3; cur_hdr_or_vert = (unsigned int)((unsigned char *)verts + vertex_byte_offset);
                    vert1 = &verts[(pass_next_hdr >> 9) & 0x1ff];
                    vert2 = &verts[(pass_next_hdr >> 18) & 0x1ff];
                    GTE_MFC2(17, z0);
                    GTE_MFC2(18, z1);
                    GTE_MFC2(19, z2);
                    pass_cull_s = 0x08000000;
                    pass_cull_s &= pass_v3_0;
                    GTE_NCLIP();
                    g3_ft4_bias_cull = pass_prefetch_hdr >> 23;
                    if (z0 < z1) z0 = z1;
                    g3_ft4_bias_cull &= 0x30;
                    if (z0 < z2) z0 = z2;
                    z0 >>= shift;
                    GTE_MFC2(24, opz);
                    if (z0 >= 4096) z0 = 4095;
                    cull = opz & (int)pass_prefetch_hdr;
                    g3_ft4_bias_cull += z0;
                    if (cull >= 0) {
                        int fog;
                        unsigned int c0;
                        unsigned int *ot_e;
                        fog = 0;
                        if (pass_cull_s == 0) {
                            fog = flut[z0];
                        }
                        c0 = p->rgb0;
                        GTE_LD_GOURAUD_DP(c0, p->rgb1, p->rgb2, fog);
                        ot_e = ot + g3_ft4_bias_cull;
                        GTE_DPCT();
                        {
                            unsigned int sh = (unsigned int)pkt << 8;
                            unsigned int ot_next;
                            pkt->tag = tag;
                            LWL_OFF(ot_next, ot_e, 2);
                            SWL_OFF(sh, ot_e, 2);
                            SWL_OFF(ot_next, pkt, 2);
                        }
                        GTE_SWC2_V(20, pkt->r0);
                        GTE_SWC2_V(21, pkt->r1);
                        GTE_SWC2_V(22, pkt->r2);
                        GTE_SWC2_V(12, pkt->x1);
                        GTE_SWC2_V(13, pkt->x0);
                        GTE_SWC2_V(14, pkt->x2);
                        pkt++;
                    }
                    p++;
                } while (untextured_tri_count != 0);
            }
            cur_mesh = ctx->mesh;
            ctx->pkt = pkt;
            ctx->poly_ptr = p;
        }
    }

    /* 4. POLY_G4 */
    {
        int ot_bias;
        unsigned int *ot_e;
        unsigned int vertex_byte_offset;
        int count;
        CoursePolyG4 *p;
        count = ((CourseBlockMesh *)cur_mesh)->n_g4;
        p = (CoursePolyG4 *)ctx->poly_ptr;
        ctx->mesh = (CourseBlockMesh *)cur_mesh;
        if ((unsigned short)count != 0) {
            unsigned int hdr;
            POLY_G4 *pkt;
            SVECTOR *verts;
            unsigned short *flut;
            int shift;
            unsigned int *ot;
            SVECTOR *vert1;
            SVECTOR *vert2;
            hdr = p->hdr;
            pkt = (POLY_G4 *)ctx->pkt;
            verts = ctx->verts;
            ot = ctx->ot;
            shift = ctx->pos_shift;
            flut = ctx->fog_lut;
            vertex_byte_offset = (hdr & 0x1ff) << 3; cur_hdr_or_vert = (unsigned int)((unsigned char *)verts + vertex_byte_offset);
            vert1 = &verts[(hdr >> 9) & 0x1ff];
            vert2 = &verts[(hdr >> 18) & 0x1ff];
            if (count != 0) {
                unsigned int tag = 0x08000000;
                do {
                    int opz1;
                    int z0;
                    int z1;
                    int z2;
                    int z3;
                    unsigned int nofog;
                    int opz2;
                    GTE_LOAD_V012(vert1, vert2, (SVECTOR *)cur_hdr_or_vert);
                    count--;
                    pass_w1_cur_hdr = hdr;
                    GTE_RTPT();
                    quad_vertex_and_flags = p->w1;
                    hdr = p[1].hdr;
                    {
                        unsigned int *vert3 = (unsigned int *)&verts[quad_vertex_and_flags & 0x1ff];
                        pass_v3_0 = vert3[0];
                        quad_v3_z = vert3[1];
                    }
                    GTE_NCLIP();
                    vertex_byte_offset = (hdr & 0x1ff) << 3; cur_hdr_or_vert = (unsigned int)((unsigned char *)verts + vertex_byte_offset);
                    vert1 = &verts[(hdr >> 9) & 0x1ff];
                    GTE_MT_V0_READ_OPZ(pass_v3_0, quad_v3_z, opz1);
                    GTE_SWC2_V(12, pkt->x1);
                    GTE_MFC2(17, z0);
                    GTE_MFC2(18, z1);
                    GTE_MFC2(19, z2);
                    opz1 = -opz1;
                    nofog = 0x08000000;
                    GTE_RTPS();
                    ot_bias = pass_w1_cur_hdr >> 23;
                    if (z0 < z1) z0 = z1;
                    ot_bias &= 0x30;
                    if (z0 < z2) z0 = z2;
                    vert2 = &verts[(hdr >> 18) & 0x1ff];
                    GTE_LD_RGB_READ_SZ3(p->rgb0, z3);
                    {
                        int cull = (int)pass_w1_cur_hdr & opz1;
                        opz1 = cull;
                    }
                    {
                        int cmp = z0 < z3;
                        GTE_NCLIP();
                        if (cmp) z0 = z3;
                        z0 >>= shift;
                    }
                    {
                        int lt = z0 < 4096;
                        nofog &= quad_vertex_and_flags;
                        if (!lt) z0 = 4095;
                    }
                    {
                        int fog;
                        fog = 0;
                        if (nofog == 0) {
                            fog = flut[z0];
                        }
                        GTE_MFC2(24, opz2);
                        COURSE_MTC2(8, fog);
                    }
                    opz1 &= opz2;
                    ot_bias += z0;
                    GTE_DPCS();
                    if (opz1 >= 0) {
                        unsigned int c1;
                        unsigned int c2;
                        unsigned int c3;
                        ot_bias <<= 2;
                        ot_e = (unsigned int *)((unsigned char *)ot + ot_bias);
                        c1 = p->rgb1;
                        c2 = p->rgb2;
                        c3 = p->rgb3;
                        GTE_SWC2_V(22, pkt->r0);
                        GTE_MTC2_NR(20, c1);
                        GTE_MTC2_NR(21, c2);
                        GTE_MTC2_NR(22, c3);
                        GTE_DPCT();
                        pkt->tag = tag;
                        GTE_SWC2_V(12, pkt->x3);
                        GTE_SWC2_V(13, pkt->x0);
                        GTE_SWC2_V(14, pkt->x2);
                        ADD_PRIM(ot_e, pkt);
                        GTE_SWC2_V(20, pkt->r1);
                        GTE_SWC2_V(21, pkt->r3);
                        GTE_SWC2_V(22, pkt->r2);
                        pkt++;
                    }
                    p++;
                } while (count != 0);
            }
            cur_mesh = ctx->mesh;
            ctx->pkt = pkt;
            ctx->poly_ptr = p;
        }
    }

    {
        int pass_subdiv_depth;
    SVECTOR *ft3_v1_ft4_verts;
    SVECTOR *ft3_v0_gt3_verts;
    /* 5. POLY_FT3 */
    {
        int opz;
        int tri_count;
        CourseBlockSubdivVert *edge_start;
        SVECTOR *vert2;
        CoursePolyFlat *p;
        tri_count = ((CourseBlockMesh *)cur_mesh)->n_ft3;
        p = (CoursePolyFlat *)ctx->poly_ptr;
        ctx->mesh = (CourseBlockMesh *)cur_mesh;
        if ((unsigned short)tri_count != 0) {
            PktFT3 *pkt;
            SVECTOR *verts;
            int shift;
            unsigned short *flut;
            pkt = (PktFT3 *)ctx->pkt;
            verts = ctx->verts;
            pass_ot_base = ctx->ot;
            shift = ctx->pos_shift;
            flut = ctx->fog_lut;
            cur_hdr_or_vert = p->hdr;
            pass_tex_table = ctx->tex_table;
            ft3_v0_gt3_verts = &verts[cur_hdr_or_vert & 0x1ff];
            ft3_v1_ft4_verts = &verts[(cur_hdr_or_vert >> 9) & 0x1ff];
            vert2 = &verts[(cur_hdr_or_vert >> 18) & 0x1ff];
            if (tri_count != 0) {
                do {
                    int fog;
                    unsigned int w1;
                    CourseTexEntry *te;
                    int z0;
                    int z1;

                    GTE_LOAD_V012(ft3_v1_ft4_verts, ft3_v0_gt3_verts, vert2);
                    tri_count--;
                    pass_cur_hdr_slot = cur_hdr_or_vert;
                    GTE_RTPT();
                    cur_hdr_or_vert = p[1].hdr;
                    w1 = p->w1;
                    ft3_v0_gt3_verts = &verts[cur_hdr_or_vert & 0x1ff];
                    ft3_v1_ft4_verts = &verts[(cur_hdr_or_vert >> 9) & 0x1ff];
                    vert2 = &verts[(cur_hdr_or_vert >> 18) & 0x1ff];
                    te = &((CourseTexEntry *)pass_tex_table)[(w1 << 9) >> 18];
                    GTE_MFC2(17, z0);
                    GTE_MFC2(18, z1);
                    GTE_MFC2(19, pass_subdiv_p1_z2);
                    tri_no_fog = 0x08000000;
                    tri_no_fog &= w1;
                    GTE_NCLIP();
                    tri_ot_index = pass_cur_hdr_slot >> 23;
                    if (z0 < z1) z0 = z1;
                    tri_ot_index &= 0x30;
                    if (z0 < (int)pass_subdiv_p1_z2) z0 = (int)pass_subdiv_p1_z2;
                    z0 >>= shift;
                    GTE_MFC2(24, opz);
                    if (z0 >= 4096) z0 = 4095;
                    fog = opz & (int)pass_cur_hdr_slot;
                    tri_ot_index += z0;
                    if (fog >= 0) {
                        unsigned int *ot_e;
                        unsigned int *uvp;
                        unsigned int uv2;
                        fog = 0;
                        if (tri_no_fog == 0) {
                            fog = flut[z0];
                        }
                        GTE_LD_RGB_DP(p->rgb, fog);
                        ot_e = (unsigned int *)pass_ot_base + tri_ot_index;
                        GTE_DPCS();
                        {
                            unsigned int th = te->area_thresh;
                            if (opz < 0) opz = -opz;
                            uvp = te->lo;
                            if (th < (unsigned int)opz) uvp = te->hi;
                        }
                        pass_uv0_8 = uvp[0];
                        pass_uv1 = uvp[1];
                        uv2 = uvp[2];
                        {
                            int small = opz < 800;
                            ctx->clip_pkt = pkt;
                            if (!small) {
                                CourseBlockRenderCtx *sc;
                                int thresh_v;
                                thresh_v = 5;
                                ctx->subdiv_max_depth = thresh_v;
                                thresh_v = 1152;
                                ctx->save_v2 = vert2;
                                sc = ctx;
                                ctx->poly_ptr = p;
                                ctx->save_count = tri_count;
                                ctx->save_v0 = ft3_v0_gt3_verts;
                                ctx->save_v1 = ft3_v1_ft4_verts;
                                ctx->clip_ot = ot_e;
                                ctx->clip_or_subdiv.subdiv_thresh = thresh_v;
                                ctx->scratch.subdiv_v[0].uv.pair = pass_uv0_8;
                                ctx->scratch.subdiv_v[1].uv.pair = pass_uv1;
                                ctx->scratch.subdiv_v[2].uv.pair = uv2;
                                GTE_SWC2_V(22, ctx->clip_rgb);
                                ctx->clip_tex.word = pass_uv1;
                                SWL_OFF(pass_uv0_8, ctx, 165);
                                GTE_STORE_V012_POS(ctx->scratch.subdiv_v[1].pos, ctx->scratch.subdiv_v[0].pos, ctx->scratch.subdiv_v[2].pos);
                                GTE_SWC2_V(12, ctx->scratch.subdiv_v[1].scr.sxy);
                                GTE_SWC2_V(13, ctx->scratch.subdiv_v[0].scr.sxy);
                                GTE_SWC2_V(14, ctx->scratch.subdiv_v[2].scr.sxy);
                                {
                                    CourseBlockSubdivVert **stk;
                                    CourseBlockSubdivVert *vp;
                                    CourseBlockSubdivVert *c0;
                                    CourseBlockSubdivVert *c1;

                                    tri_count = 0;
                                    stk = ctx->subdiv_stk;
                                    {
                                        void *hd;
                                        hd = ctx->clip_pkt;
                                        ctx->subdiv_stk[0] = &ctx->scratch.subdiv_v[0];
                                        ctx->subdiv_stk[1] = &ctx->scratch.subdiv_v[1];
                                        ctx->subdiv_stk[2] = &ctx->scratch.subdiv_v[2];
                                        {
                                            unsigned int r0 = ctx->clip_rgb;
                                            vp = &ctx->scratch.subdiv_v[3];
                                            ctx->subdiv_last = hd;
                                            ctx->clip_pkt_out = hd;
                                            {
                                                unsigned int bit;
                                                bit = 0x08000000;
                                                ctx->subdiv_rgb = r0 | bit;
                                            }
                                        }
                                    }
                                tri_top:
                                    {

                                        CourseBlockSubdivVert *p0 = stk[0];
                                        pass_subdiv_p1_z2 = (unsigned int)stk[1];
                                        pass_z2_i7 = (int)stk[2];
                                        {
                                            int a = p0->pos.s.vx, b = ((CourseBlockSubdivVert *)pass_subdiv_p1_z2)->pos.s.vx, c = ((CourseBlockSubdivVert *)pass_z2_i7)->pos.s.vx;
                                            vp[0].pos.s.vx = (a + b) >> 1;
                                            vp[1].pos.s.vx = (b + c) >> 1;
                                            vp[2].pos.s.vx = (c + a) >> 1;
                                        }
                                        {
                                            int a = p0->pos.s.vy, b = ((CourseBlockSubdivVert *)pass_subdiv_p1_z2)->pos.s.vy, c = ((CourseBlockSubdivVert *)pass_z2_i7)->pos.s.vy;
                                            vp[0].pos.s.vy = (a + b) >> 1;
                                            vp[1].pos.s.vy = (b + c) >> 1;
                                            vp[2].pos.s.vy = (c + a) >> 1;
                                        }
                                        {
                                            int a = p0->pos.s.vz, b = ((CourseBlockSubdivVert *)pass_subdiv_p1_z2)->pos.s.vz, c = ((CourseBlockSubdivVert *)pass_z2_i7)->pos.s.vz;
                                            vp[0].pos.s.vz = (a + b) >> 1;
                                            vp[1].pos.s.vz = (b + c) >> 1;
                                            vp[2].pos.s.vz = (c + a) >> 1;
                                        }
                                        GTE_LOAD_SUBDIV_V012(vp);
                                        {
                                            int a = p0->uv.b.u, b = ((CourseBlockSubdivVert *)pass_subdiv_p1_z2)->uv.b.u, c;
                                            GTE_RTPT();
                                            c = ((CourseBlockSubdivVert *)pass_z2_i7)->uv.b.u;
                                            vp[0].uv.b.u = (a + b) >> 1;
                                            vp[1].uv.b.u = (b + c) >> 1;
                                            vp[2].uv.b.u = (c + a) >> 1;
                                        }
                                        {
                                            int a = p0->uv.b.v, b = ((CourseBlockSubdivVert *)pass_subdiv_p1_z2)->uv.b.v, c = ((CourseBlockSubdivVert *)pass_z2_i7)->uv.b.v;
                                            vp[0].uv.b.v = (a + b) >> 1;
                                            vp[1].uv.b.v = (b + c) >> 1;
                                            vp[2].uv.b.v = (c + a) >> 1;
                                        }
                                        GTE_SWC2_V(12, vp[0].scr.sxy);
                                        GTE_SWC2_V(13, vp[1].scr.sxy);
                                        GTE_SWC2_V(14, vp[2].scr.sxy);
                                    }
                                    {
                                        int tri_edge;
                                        int subpacket_words;
                                        PktFT3 *cp;

                                        cp = (PktFT3 *)sc->clip_pkt_out;
                                        /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
                                        __asm__ volatile ("" : "=r"(cp) : "0"(cp));
                                        subpacket_words = 7;
                                        pass_cur_hdr_s = sc->clip_rgb;
                                        LWL_OFF(pass_next_hdr, sc, 165);
                                        pass_subdiv_p1_z2 = sc->clip_tex.word;
                                        /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
                                        __asm__ volatile ("" : "=r"(pass_subdiv_p1_z2) : "0"(pass_subdiv_p1_z2));
                                        tri_edge = 2;
                                        {
                                            int prev;
                                            prev = 1;
                                            do {
                                                                                                CourseBlockSubdivVert *vm;
                                                CourseBlockSubdivVert *vb;
                                                unsigned int uv_c, next_sh;
                                                int area;
                                                edge_start = stk[tri_edge];
                                                if (prev < 0) prev = 2;
                                                vm = &vp[prev];
                                                vb = stk[prev];
                                                GTE_LWC2(12, edge_start->scr.sxy);
                                                GTE_LWC2(13, vm->scr.sxy);
                                                GTE_LWC2(14, vb->scr.sxy);
                                                cp->w.len = subpacket_words;
                                                LWR_NEW(uv_c, vb, 2);
                                                GTE_NCLIP();
                                                LWR_OFF(pass_next_hdr, edge_start, 2);
                                                cp->w.uv2_pad = uv_c;
                                                LWR_OFF(pass_subdiv_p1_z2, vm, 2);
                                                cp->w.uv0_clut = pass_next_hdr;
                                                cp->w.uv1_tpage = pass_subdiv_p1_z2;
                                                next_sh = (unsigned int)(cp + 1) << 8;
                                                SWL_OFF(next_sh, cp, 2);
                                                GTE_MFC2(24, area);
                                                GTE_SWC2(12, cp->w.xy0);
                                                GTE_SWC2(13, cp->w.xy1);
                                                if (area != 0) {
                                                    GTE_SWC2_V(14, cp->w.xy2);
                                                    cp->w.rgb0 = pass_cur_hdr_s;
                                                    sc->subdiv_last = cp;
                                                    cp++;
                                                }
                                                tri_edge--;
                                                prev = tri_edge - 1;
                                            } while (tri_edge >= 0);
                                        }
                                        sc->clip_pkt_out = cp;
                                    }
                                    pass_i6 = 3;
                                    do {
                                        int prev;
                                        pass_subdiv_depth = 3;
                                        prev = pass_i6 - 1;
                                        if (pass_i6 >= 0) {
                                            do {
                                                PktFT3 *cp;
                                                unsigned int clut;
                                                int area;
                                                int thresh;
                                                if (pass_i6 == pass_subdiv_depth) {
                                                    c0 = &vp[0];
                                                    c1 = &vp[1];
                                                    pass_subdiv_p1_z2 = (unsigned int)&vp[2];
                                                } else {
                                                    c0 = stk[pass_i6];
                                                    c1 = &vp[pass_i6];
                                                    if (prev < 0) prev = 2;
                                                    pass_subdiv_p1_z2 = (unsigned int)&vp[prev];
                                                }
                                                pass_i6--;
                                                GTE_LWC2(12, c1->scr.sxy);
                                                GTE_LWC2(13, c0->scr.sxy);
                                                GTE_LWC2(14, ((CourseBlockSubdivVert *)pass_subdiv_p1_z2)->scr.sxy);
                                                pass_maxd_or_opz = sc->subdiv_max_depth;
                                                thresh = sc->clip_or_subdiv.subdiv_thresh;
                                                GTE_NCLIP();
                                                cp = (PktFT3 *)sc->clip_pkt_out;
                                                pass_maxd_or_opz = tri_count < pass_maxd_or_opz;
                                                LWL_OFF(clut, sc, 165);
                                                pass_v3_0 = sc->clip_tex.word;
                                                LWR_OFF(clut, c1, 2);
                                                LWR_OFF(pass_v3_0, c0, 2);
                                                cp->w.uv0_clut = clut;
                                                cp->w.uv1_tpage = pass_v3_0;
                                                GTE_MFC2(24, area);
                                                GTE_SWC2(12, cp->w.xy0);
                                                GTE_SWC2(13, cp->w.xy1);
                                                if (area < 0) area = -area;
                                                thresh = area < thresh;
                                                GTE_SWC2_V(14, cp->w.xy2);
                                                if (!thresh && pass_maxd_or_opz) {
                                                    goto tri_push;
                                                }
                                                clut = sc->clip_rgb;
                                                LWR_OFF(pass_v3_0, ((CourseBlockSubdivVert *)pass_subdiv_p1_z2), 2);
                                                cp->w.rgb0 = clut;
                                                clut = 7;
                                                /* kept: prevents GCC 2.7.2 loop pass from hoisting constant packet length to preheader. */
                                                __asm__ volatile ("" : "=r"(clut) : "0"(clut));
                                                cp->w.uv2_pad = pass_v3_0;
                                                {
                                                    PktFT3 *np = cp + 1;
                                                    unsigned int nsh;
                                                    cp->w.len = clut;
                                                    nsh = (unsigned int)np << 8;
                                                    SWL_OFF(nsh, cp, 2);
                                                    prev = pass_i6 - 1;
                                                    sc->subdiv_last = cp;
                                                    sc->clip_pkt_out = np;
                                                }
                                            } while (pass_i6 >= 0);
                                        }
                                        tri_count--;
                                        pass_subdiv_depth = sc->subdiv_idx[tri_count];
                                        pass_i6 = pass_subdiv_depth;
                                        stk -= 3;
                                        vp -= 3;
                                    } while (tri_count >= 0);
                                    OT_LINK_CHAIN(sc->clip_ot, sc->clip_pkt, sc->subdiv_last);
                                    pkt = (PktFT3 *)sc->clip_pkt_out;
                                    verts = ctx->verts;
                                    pass_ot_base = ctx->ot;
                                    shift = ctx->pos_shift;
                                    flut = ctx->fog_lut;
                                    pass_tex_table = ctx->tex_table;
                                    p = (CoursePolyFlat *)ctx->poly_ptr;
                                    tri_count = ctx->save_count;
                                    ft3_v0_gt3_verts = ctx->save_v0;
                                    ft3_v1_ft4_verts = ctx->save_v1;
                                    vert2 = ctx->save_v2;
                                    goto tri_done;
                                tri_push:
                                    sc->subdiv_idx[tri_count] = pass_i6;
                                    stk += 3;
                                    stk[0] = c0;
                                    vp += 3;
                                    tri_count++;
                                    stk[1] = c1;
                                    stk[2] = (CourseBlockSubdivVert *)pass_subdiv_p1_z2;
                                    goto tri_top;
                                tri_done:;
                                }
                            } else {
                                {
                                    unsigned int sh;
                                    unsigned int ot_next;
                                    pkt->p.tag = 0x07000000;
                                    sh = (unsigned int)pkt << 8;
                                    pkt->w.uv0_clut = pass_uv0_8;
                                    pkt->w.uv1_tpage = pass_uv1;
                                    pkt->w.uv2_pad = uv2;
                                    LWL_OFF(ot_next, ot_e, 2);
                                    SWL_OFF(sh, ot_e, 2);
                                    SWL_OFF(ot_next, pkt, 2);
                                }
                                GTE_SWC2_V(22, pkt->p.r0);
                                GTE_SWC2_V(12, pkt->p.x1);
                                GTE_SWC2_V(13, pkt->p.x0);
                                GTE_SWC2_V(14, pkt->p.x2);
                                pkt++;
                            }
                        }
                    }
                    p++;
                } while (tri_count != 0);
            }
            cur_mesh = ctx->mesh;
            ctx->pkt = pkt;
            ctx->poly_ptr = p;
        }
    }

    /* 6. POLY_FT4 */
    cur_hdr_or_vert = ((CourseBlockMesh *)cur_mesh)->n_ft4;
    pass_ot_base = ctx->poly_ptr;
    ctx->mesh = (CourseBlockMesh *)cur_mesh;
    if ((unsigned short)cur_hdr_or_vert != 0) {
        CourseBlockSubdivVert *edge_start;
        PktFT4 *pkt;
        int shift;
        CourseTexEntry *tex_tab;
        SVECTOR *vert0;
        SVECTOR *vert2;
        pkt = (PktFT4 *)ctx->pkt;
        ft3_v1_ft4_verts = ctx->verts;
        ot_or_tex_table = ctx->ot;
        shift = ctx->pos_shift;
        fog_lut_or_mask = (unsigned int)ctx->fog_lut;
        pass_cur_hdr_s = ((CoursePolyFlat *)pass_ot_base)->hdr;
        tex_tab = ctx->tex_table;
        vert0 = &ft3_v1_ft4_verts[pass_cur_hdr_s & 0x1ff];
        cur_vert_or_ot = &ft3_v1_ft4_verts[(pass_cur_hdr_s >> 9) & 0x1ff];
        vert2 = &ft3_v1_ft4_verts[(pass_cur_hdr_s >> 18) & 0x1ff];
        if (cur_hdr_or_vert != 0) {
            do {
                unsigned int ft4_no_fog;
                int z0;
                int z1;
                int z2;
                int z3;
                int opz2;
                GTE_LWC2_V3_SAVE0_POS(((SVECTOR *)cur_vert_or_ot), vert2, vert0, ctx->scratch.subdiv_v[1].pos);
                cur_hdr_or_vert--;
                pass_uv1 = pass_cur_hdr_s;
                GTE_RTPT();
                pass_w1_cur_hdr = ((CoursePolyFlat *)pass_ot_base)->w1;
                pass_cur_hdr_s = ((CoursePolyFlat *)pass_ot_base)[1].hdr;
                {
                    unsigned int *vert3 = (unsigned int *)&ft3_v1_ft4_verts[pass_w1_cur_hdr & 0x1ff];
                    pass_v3_0 = vert3[0];
                    quad_v3_z = vert3[1];
                }
                GTE_NCLIP();
                vert0 = &ft3_v1_ft4_verts[pass_cur_hdr_s & 0x1ff];
                cur_vert_or_ot = &ft3_v1_ft4_verts[(pass_cur_hdr_s >> 9) & 0x1ff];
                GTE_MT_V0_READ_OPZ(pass_v3_0, quad_v3_z, pass_maxd_or_opz);
                GTE_SWC2_V(12, pkt->p.x1);
                GTE_SWC2_V(12, ctx->scratch.subdiv_v[1].scr.sxy);
                GTE_MFC2(17, z0);
                GTE_MFC2(18, z1);
                GTE_MFC2(19, z2);
                pass_maxd_or_opz = -pass_maxd_or_opz;
                ft4_no_fog = 0x08000000;

                GTE_RTPS();
                pass_cur_hdr_slot = pass_uv1 >> 23;
                if (z0 < z1) z0 = z1;
                pass_cur_hdr_slot &= 0x30;
                if (z0 < z2) z0 = z2;
                vert2 = &ft3_v1_ft4_verts[(pass_cur_hdr_s >> 18) & 0x1ff];
                GTE_LD_RGB_READ_SZ3(((CoursePolyFlat *)pass_ot_base)->rgb, z3);
                g3_ft4_bias_cull = (int)pass_uv1 & pass_maxd_or_opz;
                {
                    int cmp = z0 < z3;
                    GTE_NCLIP();
                    if (cmp) z0 = z3;
                    z0 >>= shift;
                }
                {
                    int lt = z0 < 4096;
                    ft4_no_fog &= pass_w1_cur_hdr;
                    if (!lt) z0 = 4095;
                }
                {
                    int fog;
                    fog = 0;
                    if (ft4_no_fog == 0) {
                        fog = ((unsigned short *)fog_lut_or_mask)[z0];
                    }
                    GTE_MFC2(24, opz2);
                    COURSE_MTC2(8, fog);
                }
                g3_ft4_bias_cull &= opz2;
                pass_cur_hdr_slot += z0;
                GTE_DPCS();
                if (g3_ft4_bias_cull >= 0) {
                    unsigned int *ot_e;
                    CourseTexEntry *te;
                    int area;
                    void *uvp_vb;
                    unsigned int uv0;
                    unsigned int uv1;
                    unsigned int uv2;
                    ot_e = (unsigned int *)ot_or_tex_table + pass_cur_hdr_slot;
                    if (pass_maxd_or_opz < 0) pass_maxd_or_opz = -pass_maxd_or_opz;
                    {
                        unsigned int ti = pass_w1_cur_hdr >> 9;
                        te = &tex_tab[ti & 0x3fff];
                    }
                    if (opz2 < 0) opz2 = -opz2;
                    {
                        unsigned int th = te->area_thresh;

                        area = pass_maxd_or_opz + opz2;
                        uvp_vb = te->lo;
                        if (th < (unsigned int)area) uvp_vb = te->hi;
                    }
                    uv0 = ((unsigned int *)uvp_vb)[0];
                    uv1 = ((unsigned int *)uvp_vb)[1];
                    uv2 = ((unsigned int *)uvp_vb)[2];
                    {
                        int small = area < 1568;
                        ctx->clip_pkt = pkt;
                        if (!small) {
                            CourseBlockRenderCtx *sc;
                            int thresh_v;
                            ctx->subdiv_max_depth = 5;
                            thresh_v = 2048;
                            sc = ctx;
                            ctx->save_hdr = pass_cur_hdr_s;
                            ctx->save_v0 = vert0;
                            ctx->clip_ot = ot_e;
                            ctx->clip_or_subdiv.subdiv_thresh = thresh_v;
                            GTE_SWC2_V(22, ctx->clip_rgb);
                            ctx->clip_tex.word = uv1;
                            SWL_OFF(uv0, ctx, 165);
                            ctx->scratch.subdiv_v[0].uv.pair = uv0;
                            ctx->scratch.subdiv_v[1].uv.pair = uv1;
                            ctx->scratch.subdiv_v[2].uv.pair = uv2;
                            SWL_OFF(uv2, ctx, 355);
                            GTE_STORE_V012_POS(ctx->scratch.subdiv_v[3].pos, ctx->scratch.subdiv_v[2].pos, ctx->scratch.subdiv_v[0].pos);
                            GTE_SWC2_V(12, ctx->scratch.subdiv_v[2].scr.sxy);
                            GTE_SWC2_V(13, ctx->scratch.subdiv_v[0].scr.sxy);
                            GTE_SWC2_V(14, ctx->scratch.subdiv_v[3].scr.sxy);
                            {
                                int is_2x2 = area < 3136;
                                if (is_2x2) {
                                /* Fast 1-level 2x2 quad subdivision (6 POLY_FT4s: 4 subquads + 2 T-fillers) */
                                unsigned int mask;
                                PktFT4 *q;
                                unsigned int rgb;
                                unsigned short clut_s;
                                unsigned short tpage_s;
                                unsigned int base_tag;
                                q = (PktFT4 *)ctx->clip_pkt;
                                rgb = ctx->clip_rgb;
                                clut_s = ctx->clip_tex.h.clut;
                                tpage_s = ctx->clip_tex.h.tpage;
                                mask = 0x00ffffff;
                                is_2x2 = 0x09000000;
                                base_tag = ((unsigned int)q & mask) | (unsigned int)is_2x2;
                                q[0].p.tag = base_tag + 40;
                                q[1].p.tag = base_tag + 80;
                                q[2].p.tag = base_tag + 120;
                                q[3].p.tag = base_tag + 160;
                                q[4].p.tag = base_tag + 200;
                                q[5].p.tag = base_tag;
                                q[0].w.rgb0 = rgb;
                                q[1].w.rgb0 = rgb;
                                q[2].w.rgb0 = rgb;
                                q[3].w.rgb0 = rgb;
                                q[4].w.rgb0 = rgb;
                                q[5].w.rgb0 = rgb;
                                q[0].p.clut = clut_s;
                                q[1].p.clut = clut_s;
                                q[2].p.clut = clut_s;
                                q[3].p.clut = clut_s;
                                q[4].p.clut = clut_s;
                                q[5].p.clut = clut_s;
                                q[0].p.tpage = tpage_s;
                                q[1].p.tpage = tpage_s;
                                q[2].p.tpage = tpage_s;
                                q[3].p.tpage = tpage_s;
                                q[4].p.tpage = tpage_s;
                                q[5].p.tpage = tpage_s;
                                {
                                    unsigned int sxy0;
                                    unsigned int sxy1;
                                    unsigned int sxy2;
                                    unsigned int sxy3;
                                    sxy0 = ctx->scratch.subdiv_v[0].scr.sxy;
                                    sxy1 = ctx->scratch.subdiv_v[1].scr.sxy;
                                    sxy2 = ctx->scratch.subdiv_v[2].scr.sxy;
                                    sxy3 = ctx->scratch.subdiv_v[3].scr.sxy;
                                    q[5].w.xy0 = sxy0;
                                    q[0].w.xy2 = sxy0;
                                    q[0].w.xy0 = sxy1;
                                    q[1].w.xy0 = sxy1;
                                    q[2].w.xy2 = sxy1;
                                    q[2].w.xy0 = sxy2;
                                    q[3].w.xy2 = sxy2;
                                    q[3].w.xy0 = sxy3;
                                    q[4].w.xy0 = sxy3;
                                    q[5].w.xy2 = sxy3;
                                }
                                {
                                    unsigned short u0;
                                    unsigned short u1;
                                    unsigned short u2;
                                    unsigned short u3;
                                    u0 = ctx->scratch.subdiv_v[0].uv.pair;
                                    u1 = ctx->scratch.subdiv_v[1].uv.pair;
                                    u2 = ctx->scratch.subdiv_v[2].uv.pair;
                                    u3 = ctx->scratch.subdiv_v[3].uv.pair;
                                    q[5].h.uv0 = u0;
                                    q[0].h.uv2 = u0;
                                    q[0].h.uv0 = u1;
                                    q[1].h.uv0 = u1;
                                    q[2].h.uv2 = u1;
                                    q[2].h.uv0 = u2;
                                    q[3].h.uv2 = u2;
                                    q[3].h.uv0 = u3;
                                    q[4].h.uv0 = u3;
                                    q[5].h.uv2 = u3;
                                }
                                {
                                    int c0;
                                    int c1;
                                    {
                                        int edge_sum;
                                        int c2;
                                        int c3;
                                        int mid;
                                        c0 = ctx->scratch.subdiv_v[0].pos.s.vx;
                                        c1 = ctx->scratch.subdiv_v[1].pos.s.vx;
                                        c2 = ctx->scratch.subdiv_v[2].pos.s.vx;
                                        c3 = ctx->scratch.subdiv_v[3].pos.s.vx;
                                        edge_sum = c0 + c1;
                                        mid = (edge_sum + c2 + c3) >> 2;
                                        ctx->scratch.subdiv_v[4].pos.s.vx = mid;
                                        edge_sum >>= 1;
                                        ctx->scratch.subdiv_v[5].pos.s.vx = edge_sum;
                                        c1 = (c1 + c2) >> 1;
                                        c2 = (c2 + c3) >> 1;
                                        c3 = (c3 + c0) >> 1;
                                        ctx->scratch.subdiv_v[6].pos.s.vx = c1;
                                        ctx->scratch.subdiv_v[7].pos.s.vx = c2;
                                        ctx->scratch.subdiv_v[8].pos.s.vx = c3;
                                        c0 = ctx->scratch.subdiv_v[0].pos.s.vy;
                                        c1 = ctx->scratch.subdiv_v[1].pos.s.vy;
                                        c2 = ctx->scratch.subdiv_v[2].pos.s.vy;
                                        c3 = ctx->scratch.subdiv_v[3].pos.s.vy;
                                        edge_sum = c0 + c1;
                                        mid = (edge_sum + c2 + c3) >> 2;
                                        ctx->scratch.subdiv_v[4].pos.s.vy = mid;
                                        edge_sum >>= 1;
                                        ctx->scratch.subdiv_v[5].pos.s.vy = edge_sum;
                                        c1 = (c1 + c2) >> 1;
                                        c2 = (c2 + c3) >> 1;
                                        c3 = (c3 + c0) >> 1;
                                        ctx->scratch.subdiv_v[6].pos.s.vy = c1;
                                        ctx->scratch.subdiv_v[7].pos.s.vy = c2;
                                        ctx->scratch.subdiv_v[8].pos.s.vy = c3;
                                        c0 = ctx->scratch.subdiv_v[0].pos.s.vz;
                                        c1 = ctx->scratch.subdiv_v[1].pos.s.vz;
                                        c2 = ctx->scratch.subdiv_v[2].pos.s.vz;
                                        c3 = ctx->scratch.subdiv_v[3].pos.s.vz;
                                        edge_sum = c0 + c1;
                                        mid = (edge_sum + c2 + c3) >> 2;
                                        ctx->scratch.subdiv_v[4].pos.s.vz = mid;
                                        edge_sum >>= 1;
                                        ctx->scratch.subdiv_v[5].pos.s.vz = edge_sum;
                                        c1 = (c1 + c2) >> 1;
                                        c2 = (c2 + c3) >> 1;
                                        c3 = (c3 + c0) >> 1;
                                        ctx->scratch.subdiv_v[6].pos.s.vz = c1;
                                        ctx->scratch.subdiv_v[7].pos.s.vz = c2;
                                        ctx->scratch.subdiv_v[8].pos.s.vz = c3;
                                    }
                                    {
                                        /* kept: GCC 2.7.2 global-alloc reassigns $v1 across 159 insns when unpinned. */
                                        register unsigned int s01 __asm__("$3");
                                        GTE_LOAD_2X2_MID012(sc);
                                        {
                                            unsigned int u2, u3;
                                            c0 = ctx->scratch.subdiv_v[0].uv.b.u;
                                            c1 = ctx->scratch.subdiv_v[1].uv.b.u;
                                            GTE_RTPT();
                                            u2 = ctx->scratch.subdiv_v[2].uv.b.u;
                                            u3 = ctx->scratch.subdiv_v[3].uv.b.u;
                                            {
                                                unsigned int m;
                                                s01 = c0 + c1;
                                                m = (s01 + u2 + u3) >> 2;
                                                s01 >>= 1;
                                                c1 = (c1 + u2) >> 1;
                                                ctx->scratch.subdiv_v[4].uv.b.u = m;
                                                ctx->scratch.subdiv_v[5].uv.b.u = s01;
                                                ctx->scratch.subdiv_v[6].uv.b.u = c1;
                                                ctx->scratch.subdiv_v[7].uv.b.u = (u2 + u3) >> 1;
                                                ctx->scratch.subdiv_v[8].uv.b.u = (u3 + c0) >> 1;
                                            }
                                        }
                                        GTE_SWC2_V(12, q[0].w.xy1);
                                        GTE_SWC2_V(12, q[1].w.xy1);
                                        GTE_SWC2_V(13, q[2].w.xy1);
                                        GTE_SWC2_V(13, q[3].w.xy3);
                                        GTE_SWC2_V(13, q[4].w.xy3);
                                        GTE_SWC2_V(14, q[3].w.xy1);
                                        GTE_SWC2_V(14, q[4].w.xy1);
                                        GTE_LOAD_2X2_MID34(sc);
                                        {
                                            unsigned int v0u, v1u, v2u, v3u;
                                            v0u = ctx->scratch.subdiv_v[0].uv.b.v;
                                            v1u = ctx->scratch.subdiv_v[1].uv.b.v;
                                            GTE_RTPT();
                                            v2u = ctx->scratch.subdiv_v[2].uv.b.v;
                                            v3u = ctx->scratch.subdiv_v[3].uv.b.v;
                                            s01 = v0u + v1u;
                                            ctx->scratch.subdiv_v[4].uv.b.v = (s01 + v2u + v3u) >> 2;
                                            ctx->scratch.subdiv_v[5].uv.b.v = s01 >> 1;
                                            ctx->scratch.subdiv_v[6].uv.b.v = (v1u + v2u) >> 1;
                                            ctx->scratch.subdiv_v[7].uv.b.v = (v2u + v3u) >> 1;
                                            ctx->scratch.subdiv_v[8].uv.b.v = (v3u + v0u) >> 1;
                                        }
                                    }
                                }
                                GTE_SWC2_V(12, q[5].w.xy1);
                                GTE_SWC2_V(12, q[0].w.xy3);
                                GTE_SWC2_V(12, q[1].w.xy3);
                                GTE_SWC2_V(13, q[1].w.xy2);
                                GTE_SWC2_V(13, q[2].w.xy3);
                                GTE_SWC2_V(13, q[4].w.xy2);
                                GTE_SWC2_V(13, q[5].w.xy3);
                                {
                                    unsigned short m4;
                                    unsigned short m5;
                                    unsigned short m6;
                                    unsigned short m7;
                                    unsigned short m8;
                                    m4 = ctx->scratch.subdiv_v[4].uv.pair;
                                    m5 = ctx->scratch.subdiv_v[5].uv.pair;
                                    m6 = ctx->scratch.subdiv_v[6].uv.pair;
                                    m7 = ctx->scratch.subdiv_v[7].uv.pair;
                                    m8 = ctx->scratch.subdiv_v[8].uv.pair;
                                    q[1].h.uv2 = m4;
                                    q[2].h.uv3 = m4;
                                    q[4].h.uv2 = m4;
                                    q[5].h.uv3 = m4;
                                    q[0].h.uv1 = m5;
                                    q[1].h.uv1 = m5;
                                    q[2].h.uv1 = m6;
                                    q[3].h.uv3 = m6;
                                    q[4].h.uv3 = m6;
                                    q[3].h.uv1 = m7;
                                    q[4].h.uv1 = m7;
                                    q[5].h.uv1 = m8;
                                    q[0].h.uv3 = m8;
                                    q[1].h.uv3 = m8;
                                }
                                {
                                    unsigned int *sot;
                                    unsigned int old;
                                    unsigned int qsh;
                                    sot = ctx->clip_ot;
                                    ctx->subdiv_last = &q[5];
                                    ctx->clip_pkt_out = &q[6];
                                    /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
                                    __asm__ volatile ("" : "=r"(q) : "0"(q));
                                    qsh = (unsigned int)q << 8;
                                    LWL_OFF(old, sot, 2);
                                    SWL_OFF(qsh, sot, 2);
                                    SWL_OFF(old, q, 202);
                                }
                            } else {
                                                                    CourseBlockSubdivVert **stk;
                                CourseBlockSubdivVert *vp;
                                CourseBlockSubdivVert *c0;
                                CourseBlockSubdivVert *c2;
                                CourseBlockSubdivVert *c3;
                                                                    PktFT3 *hd_cp;
                                goto quad_init;
                            quad_push:
                                sc->subdiv_idx[pass_subdiv_depth] = pass_z2_i7;
                                stk += 4;
                                vp += 5;
                                pass_subdiv_depth++;
                                stk[0] = c0;
                                stk[1] = edge_start;
                                stk[2] = c2;
                                stk[3] = c3;
                                goto quad_top;
                            quad_init:
                                {
                                    pass_cull_s = 0xf7ffffff;
                                                                            pass_subdiv_depth = 0;
                                    stk = sc->subdiv_stk;
                                    vp = &sc->scratch.subdiv_v[4];
                                    {
                                                                                    unsigned int r0;
                                        hd_cp = (PktFT3 *)sc->clip_pkt;
                                        r0 = sc->clip_rgb;
                                        sc->subdiv_stk[0] = &sc->scratch.subdiv_v[0];
                                        sc->subdiv_stk[1] = &sc->scratch.subdiv_v[1];
                                        sc->subdiv_stk[2] = &sc->scratch.subdiv_v[2];
                                        sc->subdiv_stk[3] = &sc->scratch.subdiv_v[3];
                                        r0 &= pass_cull_s;
                                        sc->subdiv_last = hd_cp;
                                        sc->clip_pkt_out = hd_cp;
                                        sc->subdiv_rgb = r0;
                                    }
                                }
                            quad_top:
                                {
                                    CourseBlockSubdivVert *p0 = stk[0], *p1 = stk[1], *p2 = stk[2], *p3 = stk[3];
                                    {
                                        int x1 = p1->pos.s.vx, x2 = p2->pos.s.vx, x0 = p0->pos.s.vx, x3 = p3->pos.s.vx;
                                        vp[2].pos.s.vx = (x1 + x2) >> 1;
                                        vp[4].pos.s.vx = (x3 + x0) >> 1;
                                        vp[1].pos.s.vx = (x0 + x1) >> 1;
                                        vp[3].pos.s.vx = (x2 + x3) >> 1;
                                        vp[0].pos.s.vx = (x0 + x1 + x2 + x3) >> 2;
                                    }
                                    {
                                        int y1 = p1->pos.s.vy, y2 = p2->pos.s.vy, y0 = p0->pos.s.vy, y3 = p3->pos.s.vy;
                                        vp[2].pos.s.vy = (y1 + y2) >> 1;
                                        vp[4].pos.s.vy = (y3 + y0) >> 1;
                                        vp[1].pos.s.vy = (y0 + y1) >> 1;
                                        vp[3].pos.s.vy = (y2 + y3) >> 1;
                                        vp[0].pos.s.vy = (y0 + y1 + y2 + y3) >> 2;
                                    }
                                    {
                                        int z1p = p1->pos.s.vz, z2p = p2->pos.s.vz, z0p = p0->pos.s.vz, z3p = p3->pos.s.vz;
                                        vp[2].pos.s.vz = (z1p + z2p) >> 1;
                                        vp[4].pos.s.vz = (z3p + z0p) >> 1;
                                        vp[1].pos.s.vz = (z0p + z1p) >> 1;
                                        vp[3].pos.s.vz = (z2p + z3p) >> 1;
                                        vp[0].pos.s.vz = (z0p + z1p + z2p + z3p) >> 2;
                                    }
                                    GTE_LOAD_SUBDIV_V012(vp);
                                    {
                                        int u0, u1, u3, u2, ut;
                                        u0 = p0->uv.b.u; u1 = p1->uv.b.u;
                                        GTE_RTPT();
                                        u2 = p2->uv.b.u; u3 = p3->uv.b.u;
                                        ut = (u1 + u2) >> 1;
                                        vp[2].uv.b.u = ut;
                                        ut = (u3 + u0) >> 1;
                                        vp[4].uv.b.u = ut;
                                        u0 += u1;
                                        ut = u0 >> 1;
                                        vp[1].uv.b.u = ut;
                                        ut = (u2 + u3) >> 1;
                                        vp[3].uv.b.u = ut;
                                        u0 = (u0 + u2 + u3) >> 2;
                                        vp[0].uv.b.u = u0;
                                        GTE_SWC2_V(12, vp[0].scr.sxy);
                                        GTE_SWC2_V(13, vp[1].scr.sxy);
                                        GTE_SWC2_V(14, vp[2].scr.sxy);
                                        GTE_LOAD_SUBDIV_V34(vp);
                                        u0 = p0->uv.b.v; u1 = p1->uv.b.v;
                                        GTE_RTPT();
                                        u2 = p2->uv.b.v; u3 = p3->uv.b.v;
                                        ut = (u1 + u2) >> 1;
                                        vp[2].uv.b.v = ut;
                                        ut = (u3 + u0) >> 1;
                                        vp[4].uv.b.v = ut;
                                        u0 += u1;
                                        ut = u0 >> 1;
                                        vp[1].uv.b.v = ut;
                                        ut = (u2 + u3) >> 1;
                                        vp[3].uv.b.v = ut;
                                        u0 = (u0 + u2 + u3) >> 2;
                                        vp[0].uv.b.v = u0;
                                    }
                                    GTE_SWC2_V(13, vp[3].scr.sxy);
                                    GTE_SWC2_V(14, vp[4].scr.sxy);
                                }
                                {
                                    int ft3_words;
                                    unsigned int clut;
                                    hd_cp = (PktFT3 *)sc->clip_pkt_out;
                                    /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
                                    __asm__ volatile ("" : "=r"(hd_cp) : "0"(hd_cp));
                                    ft3_words = 7;
                                    LOAD_SUBDIV_TEX(pass_uv0_8, clut, sc->clip_tex.word);
                                    pass_i6 = 3;
                                    do {
                                        CourseBlockSubdivVert *va;
                                        CourseBlockSubdivVert *vm;
                                        unsigned int uv_m;
                                        int earea;
                                        uvp_vb = stk[1];
                                        va = stk[0];
                                        vm = &vp[1];
                                        if (pass_i6 == 0) uvp_vb = stk[-3];
                                        GTE_LWC2(12, va->scr.sxy);
                                        GTE_LWC2(13, ((CourseBlockSubdivVert *)uvp_vb)->scr.sxy);
                                        GTE_LWC2(14, vm->scr.sxy);
                                        pass_i6--;
                                        stk++;
                                        GTE_NCLIP();
                                        {
                                            unsigned int rgb1 = sc->subdiv_rgb;
                                            LWR_OFF(clut, va, 2);
                                            hd_cp->w.rgb0 = rgb1;
                                        }
                                        LWR_OFF(pass_uv0_8, (CourseBlockSubdivVert *)uvp_vb, 2);
                                        hd_cp->w.uv0_clut = clut;
                                        LWR_NEW(uv_m, vm, 2);
                                        hd_cp->w.uv1_tpage = pass_uv0_8;
                                        hd_cp->w.uv2_pad = uv_m;
                                        GTE_MFC2(24, earea);
                                        GTE_SWC2(12, hd_cp->w.xy0);
                                        GTE_SWC2(13, hd_cp->w.xy1);
                                        if (earea != 0) {
                                            PktFT3 *np;
                                            unsigned int nsh;
                                            GTE_SWC2_V(14, hd_cp->w.xy2);
                                            np = hd_cp + 1;
                                            nsh = (unsigned int)np << 8;
                                            hd_cp->w.len = ft3_words;
                                            SWL_OFF(nsh, hd_cp, 2);
                                            sc->subdiv_last = hd_cp;
                                            hd_cp = np;
                                        }
                                        vp++;
                                    } while (pass_i6 >= 0);
                                    sc->clip_pkt_out = hd_cp;
                                    stk -= 4;
                                    vp -= 4;
                                }
                                pass_z2_i7 = 3;
                                do {
                                    int prev;
                                    prev = pass_z2_i7 - 1;
                                    if (pass_z2_i7 >= 0) {
                                        do {
                                            prev &= 3;
                                            if ((pass_z2_i7 & 1) == 0) {
                                                c0 = stk[pass_z2_i7];
                                                edge_start = &vp[pass_z2_i7 + 1];
                                                c2 = &vp[0];
                                                c3 = &vp[prev + 1];
                                            } else {
                                                c0 = &vp[prev + 1];
                                                edge_start = stk[pass_z2_i7];
                                                c2 = &vp[pass_z2_i7 + 1];
                                                c3 = &vp[0];
                                            }
                                            pass_z2_i7--;
                                            {
                                                PktFT4 *cp;
                                                unsigned int clut;
                                                unsigned int tpage;
                                                int area1;
                                                int area2;
                                                int max_d;
                                                GTE_LWC2(12, edge_start->scr.sxy);
                                                GTE_LWC2(13, c0->scr.sxy);
                                                GTE_LWC2(14, c2->scr.sxy);
                                                cp = (PktFT4 *)sc->clip_pkt_out;
                                                {
                                                    unsigned int rgb0 = sc->clip_rgb;
                                                    GTE_NCLIP();
                                                    cp->w.rgb0 = rgb0;
                                                }
                                                LWL_OFF(clut, sc, 165);
                                                tpage = sc->clip_tex.word;
                                                LWR_OFF(clut, edge_start, 2);
                                                LWR_OFF(tpage, c0, 2);
                                                cp->w.uv0_clut = clut;
                                                cp->w.uv1_tpage = tpage;
                                                {
                                                    unsigned int uv2_pad;
                                                    unsigned int uv3_pad;
                                                    LWR_NEW(uv2_pad, c2, 2);
                                                    GTE_MFC2(24, area1);
                                                    GTE_LWC2(12, c3->scr.sxy);
                                                    LWR_NEW(uv3_pad, c3, 2);
                                                    cp->w.uv2_pad = uv2_pad;
                                                    {
                                                        unsigned int sxy1 = edge_start->scr.sxy;
                                                        GTE_NCLIP();
                                                        cp->w.uv3_pad = uv3_pad;
                                                        cp->w.xy0 = sxy1;
                                                        sxy1 = 9;
                                                        cp->w.len = sxy1;
                                                        sxy1 = (unsigned int)(cp + 1) << 8;
                                                        SWL_OFF(sxy1, cp, 2);
                                                    }
                                                }
                                                max_d = sc->subdiv_max_depth;
                                                GTE_MFC2(24, area2);
                                                pass_i6 = sc->clip_or_subdiv.subdiv_thresh;
                                                /* kept: GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order. */
                                                __asm__ volatile ("" : "=r"(pass_i6) : "0"(pass_i6));
                                                area2 = area1 - area2;
                                                GTE_SWC2(13, cp->w.xy1);
                                                if (area2 < 0) area2 = -area2;
                                                {
                                                    int lt = area2 < pass_i6;
                                                    int can_sub = pass_subdiv_depth < max_d;
                                                    if (!lt && can_sub) {
                                                        goto quad_push;
                                                    }
                                                }
                                                GTE_SWC2_V(14, cp->w.xy2);
                                                GTE_SWC2_V(12, cp->w.xy3);
                                                {
                                                    PktFT4 *np;
                                                    prev = pass_z2_i7 - 1;
                                                    np = cp + 1;
                                                    sc->subdiv_last = cp;
                                                    sc->clip_pkt_out = np;
                                                }
                                            }
                                        } while (pass_z2_i7 >= 0);
                                    }
                                    pass_subdiv_depth--;
                                    pass_z2_i7 = sc->subdiv_idx[pass_subdiv_depth];
                                    stk -= 4;
                                    vp -= 5;
                                } while (pass_subdiv_depth >= 0);
                                OT_LINK_CHAIN(sc->clip_ot, sc->clip_pkt, sc->subdiv_last);
                            }
                            }
                            pkt = (PktFT4 *)sc->clip_pkt_out;
                            ft3_v1_ft4_verts = ctx->verts;
                            ot_or_tex_table = ctx->ot;
                            fog_lut_or_mask = (unsigned int)ctx->fog_lut;
                            shift = ctx->pos_shift;
                            tex_tab = ctx->tex_table;
                            pass_cur_hdr_s = ctx->save_hdr;
                            vert0 = ctx->save_v0;
                        } else {
                                pkt->p.tag = 0x09000000;
                                pkt->w.uv0_clut = uv0;
                                pkt->w.uv1_tpage = uv1;
                                pkt->w.uv3_pad = uv2;
                                SWL_OFF(uv2, pkt, 29);
                                GTE_SWC2_V(12, pkt->p.x3);
                                GTE_SWC2_V(13, pkt->p.x0);
                                GTE_SWC2_V(14, pkt->p.x2);
                                ADD_PRIM(ot_e, pkt);
                                GTE_SWC2_V(22, pkt->p.r0);
                                pkt++;
                            }
                        }
                }
                pass_ot_base = (CoursePolyFlat *)pass_ot_base + 1;
            } while (cur_hdr_or_vert != 0);
        }
        cur_mesh = ctx->mesh;
        ctx->pkt = pkt;
        ctx->poly_ptr = pass_ot_base;
    }

    /* 7. POLY_GT3 */
    {
        unsigned int *ot_e;
        int count;
        int cull;
        unsigned int vertex_byte_offset;
        CoursePolyG3 *p;
        count = ((CourseBlockMesh *)cur_mesh)->n_gt3;
        p = (CoursePolyG3 *)ctx->poly_ptr;
        ctx->mesh = (CourseBlockMesh *)cur_mesh;
        if ((unsigned short)count != 0) {
            PktGT3 *pkt;
            pass_next_hdr = p->hdr;
            pkt = (PktGT3 *)ctx->pkt;
            ft3_v0_gt3_verts = ctx->verts;
            cur_vert_or_ot = ctx->ot;
            prim_tag_word = ctx->pos_shift;
            pass_ot_base = ctx->fog_lut;
            ot_or_tex_table = ctx->tex_table;
            vertex_byte_offset = (pass_next_hdr & 0x1ff) << 3; pass_tex_table = (SVECTOR *)((unsigned char *)ft3_v0_gt3_verts + vertex_byte_offset);
            vertex_byte_offset = (pass_next_hdr >> 6) & 0xff8; cur_hdr_or_vert = (unsigned int)((unsigned char *)ft3_v0_gt3_verts + vertex_byte_offset);
            cur_mesh = &ft3_v0_gt3_verts[(pass_next_hdr >> 18) & 0x1ff];
            if (count != 0) {
                fog_lut_or_mask = 0x007ffe00;

                do {
                    unsigned int th;
                    unsigned int w1;
                    CourseTexEntry *te;
                    int z0, z1, z2;
                    int bias;
                    int opz;
                    GTE_LOAD_V012((SVECTOR *)cur_hdr_or_vert, ((SVECTOR *)pass_tex_table), ((SVECTOR *)cur_mesh));
                    count--;
                    pass_cur_hdr_s = pass_next_hdr;
                    GTE_RTPT();
                    pass_next_hdr = p[1].hdr;
                    w1 = p->w1;
                    vertex_byte_offset = (pass_next_hdr & 0x1ff) << 3; pass_tex_table = (SVECTOR *)((unsigned char *)ft3_v0_gt3_verts + vertex_byte_offset);
                    vertex_byte_offset = (pass_next_hdr >> 6) & 0xff8; cur_hdr_or_vert = (unsigned int)((unsigned char *)ft3_v0_gt3_verts + vertex_byte_offset);
                    cur_mesh = &ft3_v0_gt3_verts[(pass_next_hdr >> 18) & 0x1ff];
                    th = (w1 & fog_lut_or_mask) >> 4;
                    te = (CourseTexEntry *)((unsigned char *)ot_or_tex_table + th);
                    GTE_MFC2(17, z0);
                    GTE_MFC2(18, z1);
                    GTE_MFC2(19, z2);
                    tri_no_fog = 0x08000000;
                    tri_no_fog &= w1;
                    GTE_NCLIP();
                    bias = pass_cur_hdr_s >> 23;
                    if (z0 < z1) z0 = z1;
                    bias &= 0x30;
                    if (z0 < z2) z0 = z2;
                    z0 >>= prim_tag_word;
                    GTE_MFC2(24, opz);
                    if (z0 >= 4096) z0 = 4095;
                    cull = opz & (int)pass_cur_hdr_s;
                    bias += z0;
                    if (cull >= 0) {
                        int gt3_fog;
                        unsigned int c0;
                        unsigned int *uvp;
                        unsigned int uv0;
                        unsigned int uv1;
                        unsigned int uv2;
                        gt3_fog = 0;
                        if (tri_no_fog == 0) {
                            gt3_fog = ((unsigned short *)pass_ot_base)[z0];
                        }
                        c0 = p->rgb0;
                        GTE_LD_GOURAUD_DP(c0, p->rgb1, p->rgb2, gt3_fog);
                        ot_e = (unsigned int *)cur_vert_or_ot + bias;
                        GTE_DPCT();
                        th = te->area_thresh;
                        if (opz < 0) opz = -opz;
                        uvp = te->lo;
                        if (th < (unsigned int)opz) uvp = te->hi;
                        uv0 = uvp[0];
                        uv1 = uvp[1];
                        uv2 = uvp[2];
                        {
                            unsigned int sh;
                            unsigned int ot_next;
                            /* kept: unpinning lets GCC 2.7.2 loop pass hoist 0x09000000; reusing a local frees $s7. */
                            { register unsigned int gt3_tag __asm__("$23") = 0x09000000; pkt->p.tag = gt3_tag; }
                            pkt->w.uv0_clut = uv0;
                            sh = (unsigned int)pkt << 8;
                            pkt->w.uv1_tpage = uv1;
                            pkt->w.uv2_pad = uv2;
                            LWL_OFF(ot_next, ot_e, 2);
                            SWL_OFF(sh, ot_e, 2);
                            SWL_OFF(ot_next, pkt, 2);
                        }
                        GTE_SWC2_V(20, pkt->p.r0);
                        GTE_SWC2_V(21, pkt->p.r1);
                        GTE_SWC2_V(22, pkt->p.r2);
                        GTE_SWC2_V(12, pkt->p.x1);
                        GTE_SWC2_V(13, pkt->p.x0);
                        GTE_SWC2_V(14, pkt->p.x2);
                        pkt++;
                    }
                    p++;
                } while (count != 0);
            }
            cur_mesh = ctx->mesh;
            ctx->pkt = pkt;
            ctx->poly_ptr = p;
        }
    }

    /* 8. POLY_GT4 */
    {
        unsigned int vertex_byte_offset;
        int count;
        CoursePolyG4 *p;
        count = ((CourseBlockMesh *)cur_mesh)->n_gt4;
        p = (CoursePolyG4 *)ctx->poly_ptr;
        ctx->mesh = (CourseBlockMesh *)cur_mesh;
        if ((unsigned short)count != 0) {
            PktGT4 *pkt;
            SVECTOR *verts;
            unsigned int *ot;
            int shift;
            unsigned short *flut;
            CourseTexEntry *tex_tab;
            pass_prefetch_hdr = p->hdr;
            pkt = (PktGT4 *)ctx->pkt;
            verts = ctx->verts;
            ot = ctx->ot;
            shift = ctx->pos_shift;
            flut = ctx->fog_lut;
            tex_tab = ctx->tex_table;
            vertex_byte_offset = (pass_prefetch_hdr & 0x1ff) << 3; pass_tex_table = (SVECTOR *)((unsigned char *)verts + vertex_byte_offset);
            vertex_byte_offset = (pass_prefetch_hdr >> 6) & 0xff8; cur_hdr_or_vert = (unsigned int)((unsigned char *)verts + vertex_byte_offset);
            cur_mesh = &verts[(pass_prefetch_hdr >> 18) & 0x1ff];
            if (count != 0) {
                do {
                    int opz1;
                    int z0;
                    int z1;
                    int z2;
                    int z3;
                    unsigned int nofog;
                    int bias;

                    GTE_LOAD_V012((SVECTOR *)cur_hdr_or_vert, ((SVECTOR *)cur_mesh), ((SVECTOR *)pass_tex_table));
                    count--;
                    current_header = pass_prefetch_hdr;
                    GTE_RTPT();
                    quad_vertex_and_flags = p->w1;
                    pass_prefetch_hdr = p[1].hdr;
                    {
                        unsigned int *vert3 = (unsigned int *)&verts[quad_vertex_and_flags & 0x1ff];
                        pass_v3_0 = vert3[0];
                        quad_v3_z = vert3[1];
                    }
                    GTE_NCLIP();
                    vertex_byte_offset = (pass_prefetch_hdr & 0x1ff) << 3; pass_tex_table = (SVECTOR *)((unsigned char *)verts + vertex_byte_offset);
                    vertex_byte_offset = (pass_prefetch_hdr >> 6) & 0xff8; cur_hdr_or_vert = (unsigned int)((unsigned char *)verts + vertex_byte_offset);
                    GTE_MT_V0_READ_OPZ(pass_v3_0, quad_v3_z, opz1);
                    GTE_SWC2_V(12, pkt->p.x1);
                    GTE_MFC2(17, z0);
                    GTE_MFC2(18, z1);
                    GTE_MFC2(19, z2);
                    opz1 = -opz1;
                    nofog = 0x08000000;
                    GTE_RTPS();
                    bias = current_header >> 23;
                    if (z0 < z1) z0 = z1;
                    bias &= 0x30;
                    if (z0 < z2) z0 = z2;
                    cur_mesh = &verts[(pass_prefetch_hdr >> 18) & 0x1ff];
                    GTE_LD_RGB_READ_SZ3(p->rgb0, z3);
                    pass_cull_s = (int)current_header & opz1;
                    {
                        int cmp = z0 < z3;
                        GTE_NCLIP();
                        if (cmp) z0 = z3;
                        z0 >>= shift;
                    }
                    {
                        int lt = z0 < 4096;
                        nofog &= quad_vertex_and_flags;
                        if (!lt) z0 = 4095;
                    }
                    {
                        int fog;
                        fog = 0;
                        if (nofog == 0) {
                            fog = flut[z0];
                        }
                        GTE_MFC2(24, pass_subdiv_p1_z2);
                        COURSE_MTC2(8, fog);
                    }
                    pass_cull_s &= (int)pass_subdiv_p1_z2;
                    bias += z0;
                    GTE_DPCS();
                    if (pass_cull_s >= 0) {
                        unsigned int *ot_e;
                        CourseTexEntry *te;
                        unsigned int *uvp;
                        unsigned int uv0;
                        unsigned int uv1;
                        unsigned int uv2;
                        ot_e = ot + bias;
                        {
                            unsigned int c1 = p->rgb1;
                            unsigned int c2 = p->rgb2;
                            unsigned int c3 = p->rgb3;
                            GTE_SWC2_V(22, pkt->p.r0);
                            GTE_MTC2_NR(20, c1);
                            GTE_MTC2_NR(21, c2);
                            GTE_MTC2_NR(22, c3);
                        }
                        GTE_DPCT();
                        {
                            unsigned int ti = quad_vertex_and_flags >> 9;
                            if (opz1 < 0) opz1 = -opz1;
                            te = &tex_tab[ti & 0x3fff];
                            if ((int)pass_subdiv_p1_z2 < 0) pass_subdiv_p1_z2 = -(int)pass_subdiv_p1_z2;
                        }
                        {
                            unsigned int th = te->area_thresh;
                            unsigned int area = opz1 + (int)pass_subdiv_p1_z2;
                            uvp = te->lo;
                            if (th < area) uvp = te->hi;
                        }
                        uv0 = uvp[0];
                        uv1 = uvp[1];
                        uv2 = uvp[2];
                        {
                            unsigned int word = 0x0c000000;
                            pkt->p.tag = word;
                            word = uv0;
                            pkt->w.uv0_clut = word;
                            word = uv1;
                            pkt->w.uv1_tpage = word;
                            word = uv2;
                            pkt->w.uv3_pad = word;
                        }
                        SWL_OFF(uv2, pkt, 37);
                        GTE_SWC2_V(12, pkt->p.x3);
                        GTE_SWC2_V(13, pkt->p.x0);
                        GTE_SWC2_V(14, pkt->p.x2);
                        ADD_PRIM(ot_e, pkt);
                        GTE_SWC2_V(20, pkt->p.r1);
                        GTE_SWC2_V(21, pkt->p.r3);
                        GTE_SWC2_V(22, pkt->p.r2);
                        pkt++;
                    }
                    p++;
                } while (count != 0);
            }
            cur_mesh = ctx->mesh;
            ctx->pkt = pkt;
            ctx->poly_ptr = p;
        }
    }
    }
    }

    next_poly = draw_course_billboards(ctx, ctx->poly_ptr, ((CourseBlockMesh *)cur_mesh)->n_billboards);
    draw_course_light_flares(ctx, next_poly, ((CourseBlockMesh *)cur_mesh)->n_flares);
}
