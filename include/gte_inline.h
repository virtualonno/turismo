#ifndef GTE_INLINE_H
#define GTE_INLINE_H

/* PlayStation GTE (COP2) inline instructions and GPU tag splice:
 * GTE_*() prefixes two leading `nop`s; GTE_*_B() emits the bare opcode
 * when the caller owns COP2 hazard spacing. */

#define GTE_OP_RTPS         "c2 0x180001"
#define GTE_OP_RTPT         "c2 0x280030"
#define GTE_OP_NCLIP        "c2 0x1400006"
#define GTE_OP_DPCS         "c2 0x780010"
#define GTE_OP_DPCT         "c2 0xf8002a"
#define GTE_OP_OP0          "c2 0x170000c"
#define GTE_OP_RTV0         "c2 0x486012"
#define GTE_OP_LCV0         "c2 0x4c6012"
#define GTE_OP_LCV1         "c2 0x4ce012"
#define GTE_OP_LLIR         "c2 0x4be012"
#define GTE_OP_LLV0         "c2 0x4a6012"
#define GTE_OP_LLV1         "c2 0x4ae012"
#define GTE_OP_GPF12        "c2 0x198003d"
#define GTE_OP_SQR0         "c2 0xa00428"
#define GTE_OP_LLV0BK       "c2 0x4a2012"
#define GTE_OP_LLV1BK       "c2 0x4aa012"
#define GTE_OP_LLV2BK       "c2 0x4b2012"

/* Unshifted (sf=0) integer MVMVA matrix-vector products. */
#define GTE_OP_LCIR_SF0     "c2 0x45e012"
#define GTE_OP_RTV0_SF0     "c2 0x406012"
#define GTE_OP_LCV0_SF0     "c2 0x446012"
#define GTE_OP_LLV1_SF0     "c2 0x42e012"

#define GTE_CMD_(op)        __asm__ volatile ("nop; nop; " op)
#define GTE_CMD_B_(op)      __asm__ volatile (op)

/* Padded forms with two leading `nop`s in a single asm statement. */
#define GTE_RTPS()          GTE_CMD_(GTE_OP_RTPS)
#define GTE_RTPT()          GTE_CMD_(GTE_OP_RTPT)
#define GTE_NCLIP()         GTE_CMD_(GTE_OP_NCLIP)
#define GTE_DPCS()          GTE_CMD_(GTE_OP_DPCS)
#define GTE_DPCT()          GTE_CMD_(GTE_OP_DPCT)
#define GTE_OP0()           GTE_CMD_(GTE_OP_OP0)
#define GTE_RTV0()          GTE_CMD_(GTE_OP_RTV0)
#define GTE_LCV0()          GTE_CMD_(GTE_OP_LCV0)
#define GTE_LCV1()          GTE_CMD_(GTE_OP_LCV1)
#define GTE_LLIR()          GTE_CMD_(GTE_OP_LLIR)
#define GTE_LLV0()          GTE_CMD_(GTE_OP_LLV0)
#define GTE_LLV1()          GTE_CMD_(GTE_OP_LLV1)
#define GTE_GPF12()         GTE_CMD_(GTE_OP_GPF12)
#define GTE_SQR0()          GTE_CMD_(GTE_OP_SQR0)
#define GTE_LLV0BK()        GTE_CMD_(GTE_OP_LLV0BK)
#define GTE_LLV1BK()        GTE_CMD_(GTE_OP_LLV1BK)
#define GTE_LLV2BK()        GTE_CMD_(GTE_OP_LLV2BK)
#define GTE_LCIR_SF0()      GTE_CMD_(GTE_OP_LCIR_SF0)
#define GTE_RTV0_SF0()      GTE_CMD_(GTE_OP_RTV0_SF0)
#define GTE_LCV0_SF0()      GTE_CMD_(GTE_OP_LCV0_SF0)
#define GTE_LLV1_SF0()      GTE_CMD_(GTE_OP_LLV1_SF0)

/* Bare forms without leading `nop`s; caller owns COP2 hazard spacing. */
#define GTE_RTPS_B()        GTE_CMD_B_(GTE_OP_RTPS)
#define GTE_RTPT_B()        GTE_CMD_B_(GTE_OP_RTPT)
#define GTE_NCLIP_B()       GTE_CMD_B_(GTE_OP_NCLIP)
#define GTE_DPCS_B()        GTE_CMD_B_(GTE_OP_DPCS)
#define GTE_DPCT_B()        GTE_CMD_B_(GTE_OP_DPCT)
#define GTE_OP0_B()         GTE_CMD_B_(GTE_OP_OP0)
#define GTE_RTV0_B()        GTE_CMD_B_(GTE_OP_RTV0)
#define GTE_LCV0_B()        GTE_CMD_B_(GTE_OP_LCV0)
#define GTE_LCV1_B()        GTE_CMD_B_(GTE_OP_LCV1)
#define GTE_LLIR_B()        GTE_CMD_B_(GTE_OP_LLIR)
#define GTE_LLV0_B()        GTE_CMD_B_(GTE_OP_LLV0)
#define GTE_LLV1_B()        GTE_CMD_B_(GTE_OP_LLV1)
#define GTE_GPF12_B()       GTE_CMD_B_(GTE_OP_GPF12)
#define GTE_SQR0_B()        GTE_CMD_B_(GTE_OP_SQR0)
#define GTE_LLV0BK_B()      GTE_CMD_B_(GTE_OP_LLV0BK)
#define GTE_LLV1BK_B()      GTE_CMD_B_(GTE_OP_LLV1BK)
#define GTE_LLV2BK_B()      GTE_CMD_B_(GTE_OP_LLV2BK)
#define GTE_LCIR_SF0_B()    GTE_CMD_B_(GTE_OP_LCIR_SF0)
#define GTE_RTV0_SF0_B()    GTE_CMD_B_(GTE_OP_RTV0_SF0)
#define GTE_LCV0_SF0_B()    GTE_CMD_B_(GTE_OP_LCV0_SF0)
#define GTE_LLV1_SF0_B()    GTE_CMD_B_(GTE_OP_LLV1_SF0)

/* GPU ordering-table splice (kept in this graphics-asm header): links primitive
 * p into OT entry ot through the low 24 bits of both word-aligned PS1 tag words,
 * preserving each tag's upper length byte.
 * - Both ot and p must address word-aligned PS1 GPU tag words.
 * - lwl at +2 leaves the low byte of _ot_next unspecified; swl at +2 writes only
 *   the upper 3 bytes back, so that unspecified byte is never consumed.
 * - Captures p once; early-clobber on _ot_next prevents overlap with inputs. */
#define GT_ADD_PRIM(ot, p) do { \
    void *_gt_p = (void *)(p); \
    unsigned int _ot_next; \
    __asm__ volatile ( \
        "lwl %0, 2(%1)\n\t" \
        "swl %2, 2(%1)\n\t" \
        "swl %0, 2(%3)" \
        : "=&r"(_ot_next) \
        : "r"(ot), "r"((unsigned int)_gt_p << 8), "r"(_gt_p) \
        : "memory"); \
} while (0)

/* Load the GTE identity rotation matrix (diag = 0x1000 = 4096, off-diag = 0),
 * zero translation vector ($5-$7), and set DQA=1 ($27), DQB=0 ($28).
 * Uses the fixed assembler temporary $1 ($at) under .set noat to materialize
 * 4096 directly into the COP2 control registers without consuming a C GPR. */
#define GTE_SET_IDENTITY_ROT() { \
    __asm__ volatile ("ctc2 %0, $27" : : "r"(1)); \
    __asm__ volatile ( \
        ".set push\n\t" \
        ".set noreorder\n\t" \
        ".set noat\n\t" \
        "ctc2 $0, $28\n\t" \
        "ctc2 $0, $5\n\t" \
        "ctc2 $0, $6\n\t" \
        "ctc2 $0, $7\n\t" \
        "addiu $1, $0, 4096\n\t" \
        "ctc2 $1, $0\n\t" \
        "ctc2 $0, $1\n\t" \
        "ctc2 $1, $2\n\t" \
        "ctc2 $0, $3\n\t" \
        "ctc2 $1, $4\n\t" \
        ".set pop" \
        : : : "memory"); \
}

/* COP2 register transfer and matrix/vector upload helpers. */
#ifndef GTE_CTC2
#define GTE_CTC2(reg, val) __asm__ volatile ("ctc2 %0, $" #reg : : "r"(val))
#endif
#ifndef GTE_CTC2_MEM
#define GTE_CTC2_MEM(reg, val) __asm__ volatile ("ctc2 %0, $" #reg : : "r"(val) : "memory")
#endif
#ifndef GTE_CFC2
#define GTE_CFC2(reg, dst) __asm__ volatile ("cfc2 %0, $" #reg : "=r"(dst))
#endif
#ifndef GTE_MTC2
#define GTE_MTC2(reg, val) \
    __asm__ volatile (".set noreorder; mtc2 %0, $" #reg "; .set reorder" : : "r"(val))
#endif
#ifndef GTE_MFC2_NR
#define GTE_MFC2_NR(reg, dst) \
    __asm__ volatile (".set noreorder; mfc2 %0, $" #reg "; .set reorder" : "=r"(dst))
#endif
#ifndef GTE_SWC2_NR
#define GTE_SWC2_NR(reg, mem) \
    __asm__ volatile (".set noreorder; swc2 $" #reg ", %0; .set reorder" : "=m"(mem))
#endif
#ifndef GTE_LOAD_MAT5
#define GTE_LOAD_MAT5(arr, c0, c1, c2, c3, c4) { \
    int _mat0 = *(volatile int *)&(arr)[0]; \
    int _mat1 = *(volatile int *)&(arr)[1]; \
    GTE_CTC2(c0, _mat0); \
    _mat0 = *(volatile int *)&(arr)[2]; \
    GTE_CTC2(c1, _mat1); \
    _mat1 = *(volatile int *)&(arr)[3]; \
    GTE_CTC2(c2, _mat0); \
    _mat0 = *(volatile int *)&(arr)[4]; \
    GTE_CTC2(c3, _mat1); \
    GTE_CTC2(c4, _mat0); \
}
#endif
#ifndef GTE_LOAD_VEC3
#define GTE_LOAD_VEC3(arr, c0, c1, c2) { \
    int _vec0 = *(volatile int *)&(arr)[0]; \
    int _vec1 = *(volatile int *)&(arr)[1]; \
    GTE_CTC2(c0, _vec0); \
    _vec0 = *(volatile int *)&(arr)[2]; \
    GTE_CTC2(c1, _vec1); \
    GTE_CTC2(c2, _vec0); \
}
#endif

#endif /* GTE_INLINE_H */
