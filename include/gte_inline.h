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

#define GTE_STR_(x)         #x
#define GTE_XSTR_(x)        GTE_STR_(x)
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
#ifndef GTE_GET_CTRL
#define GTE_GET_CTRL(reg, dst) __asm__ volatile ("cfc2 %0, $" #reg : "=r"(dst))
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
    int _mat0 = (arr)[0]; \
    int _mat1 = (arr)[1]; \
    GTE_CTC2_MEM(c0, _mat0); \
    _mat0 = (arr)[2]; \
    GTE_CTC2(c1, _mat1); \
    _mat1 = (arr)[3]; \
    GTE_CTC2(c2, _mat0); \
    _mat0 = (arr)[4]; \
    GTE_CTC2(c3, _mat1); \
    GTE_CTC2(c4, _mat0); \
}
#endif
#ifndef GTE_LOAD_VEC3
#define GTE_LOAD_VEC3(arr, c0, c1, c2) { \
    int _vec0 = (arr)[0]; \
    int _vec1 = (arr)[1]; \
    GTE_CTC2_MEM(c0, _vec0); \
    _vec0 = (arr)[2]; \
    GTE_CTC2(c1, _vec1); \
    GTE_CTC2(c2, _vec0); \
}
#endif

/* PlayStation GTE (COP2) inline primitives. */
#ifndef GTE_CFC2
#define GTE_CFC2(reg, dst) __asm__ volatile ("cfc2 %0, $" GTE_XSTR_(reg) : "=r"(dst))
#endif
#ifndef GTE_CTC2_NR
#define GTE_CTC2_NR(reg, val) __asm__ volatile (".set noreorder; ctc2 %0, $" GTE_XSTR_(reg) "; .set reorder" : : "r"(val))
#endif
#ifndef GTE_CTC2_ZERO
#define GTE_CTC2_ZERO(reg) __asm__ volatile ("ctc2 $0, $" GTE_XSTR_(reg))
#endif
#ifndef GTE_GET_FLAG
#define GTE_GET_FLAG(dst) __asm__ volatile ("cfc2 %0, $31" : "=r"(dst))
#endif
#ifndef GTE_GET_LZCR
#define GTE_GET_LZCR(dst) __asm__ volatile ("mfc2 %0, $31" : "=r"(dst))
#endif
#ifndef GTE_MFC2
#define GTE_MFC2(reg, dst) __asm__ volatile ("mfc2 %0, $" GTE_XSTR_(reg) : "=r"(dst))
#endif
#ifndef GTE_MTC2_NR
#define GTE_MTC2_NR(reg, val) __asm__ volatile (".set noreorder; mtc2 %0, $" GTE_XSTR_(reg) "; .set reorder" : : "r"(val))
#endif
#ifndef GTE_MTC2_NR_MEM
#define GTE_MTC2_NR_MEM(reg, val) __asm__ volatile (".set noreorder; mtc2 %0, $" GTE_XSTR_(reg) "; .set reorder" : : "r"(val) : "memory")
#endif
#ifndef GTE_MVMVA
#define GTE_MVMVA(op) __asm__ volatile ("nop; nop; c2 " GTE_XSTR_(op))
#endif
#ifndef GTE_SET_IR0
#define GTE_SET_IR0(val) __asm__ volatile ("mtc2 %0, $8" : : "r"(val))
#endif
#ifndef GTE_SET_LZCS
#define GTE_SET_LZCS(val) __asm__ volatile ("mtc2 %0, $30" : : "r"(val))
#endif

/* Register-allocated GTE (COP2) inline primitives. */
#ifndef GTE_GET_SXY0
#define GTE_GET_SXY0(dst) __asm__ volatile ("mfc2 %0, $12" : "=r"(dst))
#endif
#ifndef GTE_GPF0_RAW
#define GTE_GPF0_RAW() __asm__ volatile ("nop; nop; c2 0x190003d")
#endif
#ifndef GTE_GPL0_RAW
#define GTE_GPL0_RAW() __asm__ volatile ("nop; nop; c2 0x1a0003e")
#endif
#ifndef GTE_LWC2_OFF_NR
#define GTE_LWC2_OFF_NR(reg, base, off) __asm__ volatile (".set noreorder; lwc2 $" #reg ", " #off "(%0); .set reorder" : : "r"(base))
#endif
#ifndef GTE_LWC2_RAW
#define GTE_LWC2_RAW(reg, mem) __asm__ volatile ("lwc2 $" #reg ", %0" : : "m"(mem))
#endif
#ifndef GTE_MTC2_PLAIN
#define GTE_MTC2_PLAIN(reg, val) __asm__ volatile ("mtc2 %0, $" #reg "" : : "r"(val))
#endif
#ifndef GTE_SWC2_RAW
#define GTE_SWC2_RAW(reg, mem) __asm__ volatile ("swc2 $" #reg ", %0" : "=m"(mem))
#endif

#endif /* GTE_INLINE_H */
