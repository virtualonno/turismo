#ifndef GTE_INLINE_H
#define GTE_INLINE_H

/* Parameterized PlayStation GTE (COP2) primitives.
 * The _NR forms preserve the caller's instruction order; every local
 * assembler mode change is scoped with .set push/.set pop. */
#define GTE_STR_(x) #x
#define GTE_XSTR_(x) GTE_STR_(x)

#define GTE_OP_RTPS         0x180001
#define GTE_OP_RTPT         0x280030
#define GTE_OP_NCLIP        0x1400006
#define GTE_OP_DPCS         0x780010
#define GTE_OP_DPCT         0xf8002a
#define GTE_OP_OP0          0x170000c
#define GTE_OP_RTV0         0x486012
#define GTE_OP_LCV0         0x4c6012
#define GTE_OP_LCV1         0x4ce012
#define GTE_OP_LLIR         0x4be012
#define GTE_OP_LLV0         0x4a6012
#define GTE_OP_LLV1         0x4ae012
#define GTE_OP_GPF12        0x198003d
#define GTE_OP_SQR0         0xa00428
#define GTE_OP_LLV0BK       0x4a2012
#define GTE_OP_LLV1BK       0x4aa012
#define GTE_OP_LLV2BK       0x4b2012
#define GTE_OP_LCIR_SF0     0x45e012
#define GTE_OP_RTV0_SF0     0x406012
#define GTE_OP_LCV0_SF0     0x446012
#define GTE_OP_LLV1_SF0     0x42e012

#define GTE_CMD(op) \
    __asm__ volatile ("nop; nop; c2 " GTE_XSTR_(op))
#define GTE_CMD_EXT(op) \
    __asm__ volatile ("nop; nop; c2 " GTE_XSTR_(op) : : )
#define GTE_CMD_MEM(op) \
    __asm__ volatile ("nop; nop; c2 " GTE_XSTR_(op) : : : "memory")
#define GTE_CMD_NR(op) \
    __asm__ volatile (".set push\n\t.set noreorder\n\tnop\n\tnop\n\tc2 " GTE_XSTR_(op) "\n\t.set pop")
#define GTE_CMD_B(op) \
    __asm__ volatile ("c2 " GTE_XSTR_(op))
#define GTE_CMD_B_NR(op) \
    __asm__ volatile (".set push\n\t.set noreorder\n\tc2 " GTE_XSTR_(op) "\n\t.set pop")

#define GTE_RTPS()          GTE_CMD(GTE_OP_RTPS)
#define GTE_RTPT()          GTE_CMD(GTE_OP_RTPT)
#define GTE_NCLIP()         GTE_CMD(GTE_OP_NCLIP)
#define GTE_DPCS()          GTE_CMD(GTE_OP_DPCS)
#define GTE_DPCT()          GTE_CMD(GTE_OP_DPCT)
#define GTE_OP0()           GTE_CMD(GTE_OP_OP0)
#define GTE_RTV0()          GTE_CMD(GTE_OP_RTV0)
#define GTE_LCV0()          GTE_CMD(GTE_OP_LCV0)
#define GTE_LCV1()          GTE_CMD(GTE_OP_LCV1)
#define GTE_LLIR()          GTE_CMD(GTE_OP_LLIR)
#define GTE_LLV0()          GTE_CMD(GTE_OP_LLV0)
#define GTE_LLV1()          GTE_CMD(GTE_OP_LLV1)
#define GTE_GPF12()         GTE_CMD(GTE_OP_GPF12)
#define GTE_SQR0()          GTE_CMD(GTE_OP_SQR0)
#define GTE_LLV0BK()        GTE_CMD(GTE_OP_LLV0BK)
#define GTE_LLV1BK()        GTE_CMD(GTE_OP_LLV1BK)
#define GTE_LLV2BK()        GTE_CMD(GTE_OP_LLV2BK)
#define GTE_LCIR_SF0()      GTE_CMD(GTE_OP_LCIR_SF0)
#define GTE_RTV0_SF0()      GTE_CMD(GTE_OP_RTV0_SF0)
#define GTE_LCV0_SF0()      GTE_CMD(GTE_OP_LCV0_SF0)
#define GTE_LLV1_SF0()      GTE_CMD(GTE_OP_LLV1_SF0)
#define GTE_RTPS_B()        GTE_CMD_B(GTE_OP_RTPS)
#define GTE_RTPT_B()        GTE_CMD_B(GTE_OP_RTPT)
#define GTE_NCLIP_B()       GTE_CMD_B(GTE_OP_NCLIP)
#define GTE_DPCS_B()        GTE_CMD_B(GTE_OP_DPCS)
#define GTE_DPCT_B()        GTE_CMD_B(GTE_OP_DPCT)
#define GTE_OP0_B()         GTE_CMD_B(GTE_OP_OP0)
#define GTE_RTV0_B()        GTE_CMD_B(GTE_OP_RTV0)
#define GTE_LCV0_B()        GTE_CMD_B(GTE_OP_LCV0)
#define GTE_LCV1_B()        GTE_CMD_B(GTE_OP_LCV1)
#define GTE_LLIR_B()        GTE_CMD_B(GTE_OP_LLIR)
#define GTE_LLV0_B()        GTE_CMD_B(GTE_OP_LLV0)
#define GTE_LLV1_B()        GTE_CMD_B(GTE_OP_LLV1)
#define GTE_GPF12_B()       GTE_CMD_B(GTE_OP_GPF12)
#define GTE_SQR0_B()        GTE_CMD_B(GTE_OP_SQR0)
#define GTE_LLV0BK_B()      GTE_CMD_B(GTE_OP_LLV0BK)
#define GTE_LLV1BK_B()      GTE_CMD_B(GTE_OP_LLV1BK)
#define GTE_LLV2BK_B()      GTE_CMD_B(GTE_OP_LLV2BK)
#define GTE_LCIR_SF0_B()    GTE_CMD_B(GTE_OP_LCIR_SF0)
#define GTE_RTV0_SF0_B()    GTE_CMD_B(GTE_OP_RTV0_SF0)
#define GTE_LCV0_SF0_B()    GTE_CMD_B(GTE_OP_LCV0_SF0)
#define GTE_LLV1_SF0_B()    GTE_CMD_B(GTE_OP_LLV1_SF0)

#define GTE_MTC2(reg, val) \
    __asm__ volatile (".set noreorder; mtc2 %0, $" GTE_XSTR_(reg) "; .set reorder" : : "r"(val))
#define GTE_MFC2(reg, dst) \
    __asm__ volatile ("mfc2 %0, $" GTE_XSTR_(reg) : "=r"(dst))
#define GTE_CTC2(reg, val) \
    __asm__ volatile ("ctc2 %0, $" GTE_XSTR_(reg) : : "r"(val))
#define GTE_CFC2(reg, dst) \
    __asm__ volatile ("cfc2 %0, $" GTE_XSTR_(reg) : "=r"(dst))
#define GTE_MTC2_PAIR(reg0, val0, reg1, val1) \
    __asm__ volatile (".set noreorder; mtc2 %0, $" GTE_XSTR_(reg0) "; mtc2 %1, $" GTE_XSTR_(reg1) "; .set reorder" : : "r"(val0), "r"(val1))
#define GTE_MTC2_3(reg0, val0, reg1, val1, reg2, val2) \
    __asm__ volatile (".set push\n\t.set noreorder\n\tmtc2 %0, $" GTE_XSTR_(reg0) "\n\tmtc2 %1, $" GTE_XSTR_(reg1) "\n\tmtc2 %2, $" GTE_XSTR_(reg2) "\n\t.set pop" : : "r"(val0), "r"(val1), "r"(val2))
#define GTE_MTC2_4(reg0, val0, reg1, val1, reg2, val2, reg3, val3) \
    __asm__ volatile (".set push\n\t.set noreorder\n\tmtc2 %0, $" GTE_XSTR_(reg0) "\n\tmtc2 %1, $" GTE_XSTR_(reg1) "\n\tmtc2 %2, $" GTE_XSTR_(reg2) "\n\tmtc2 %3, $" GTE_XSTR_(reg3) "\n\t.set pop" : : "r"(val0), "r"(val1), "r"(val2), "r"(val3))
#define GTE_MTC2_3_SPLIT(reg0, val0, reg1, val1, reg2, val2) { \
    __asm__ volatile (".set noreorder\n\tmtc2 %0, $" GTE_XSTR_(reg0) : : "r"(val0)); \
    GTE_MTC2(reg1, val1); \
    GTE_MTC2(reg2, val2); \
}
#define GTE_MFC2_3(reg0, dst0, reg1, dst1, reg2, dst2) \
    __asm__ volatile (".set push\n\t.set noreorder\n\tmfc2 %0, $" GTE_XSTR_(reg0) "\n\tmfc2 %1, $" GTE_XSTR_(reg1) "\n\tmfc2 %2, $" GTE_XSTR_(reg2) "\n\t.set pop" : "=r"(dst0), "=r"(dst1), "=r"(dst2))
#define GTE_MTC2_2(reg0, val0, reg1, val1) \
    __asm__ volatile (".set noreorder\n\tmtc2 %0, $" GTE_XSTR_(reg0) "\n\tmtc2 %1, $" GTE_XSTR_(reg1) "\n\t.set reorder" : : "r"(val0), "r"(val1))
#define GTE_MFC2_2(reg0, dst0, reg1, dst1) \
    __asm__ volatile (".set noreorder\n\tmfc2 %0, $" GTE_XSTR_(reg0) "\n\tmfc2 %1, $" GTE_XSTR_(reg1) "\n\t.set reorder" : "=r"(dst0), "=r"(dst1))
#define GTE_CTC2_3(reg0, val0, reg1, val1, reg2, val2) \
    __asm__ volatile (".set noreorder\n\tctc2 %0, $" GTE_XSTR_(reg0) "\n\tctc2 %1, $" GTE_XSTR_(reg1) "\n\tctc2 %2, $" GTE_XSTR_(reg2) "\n\t.set reorder" : : "r"(val0), "r"(val1), "r"(val2))
#define GTE_CTC2_4(reg0, val0, reg1, val1, reg2, val2, reg3, val3) \
    __asm__ volatile (".set noreorder\n\tctc2 %0, $" GTE_XSTR_(reg0) "\n\tctc2 %1, $" GTE_XSTR_(reg1) "\n\tctc2 %2, $" GTE_XSTR_(reg2) "\n\tctc2 %3, $" GTE_XSTR_(reg3) "\n\t.set reorder" : : "r"(val0), "r"(val1), "r"(val2), "r"(val3))
#define GTE_LWC2_MEM2(reg0, mem0, reg1, mem1) \
    __asm__ volatile (".set noreorder\n\tlwc2 $" GTE_XSTR_(reg0) ", %0\n\tlwc2 $" GTE_XSTR_(reg1) ", %1\n\t.set reorder" : : "m"(mem0), "m"(mem1))
#define GTE_LWC2_MEM3(reg0, mem0, reg1, mem1, reg2, mem2) \
    __asm__ volatile (".set noreorder\n\tlwc2 $" GTE_XSTR_(reg0) ", %0\n\tlwc2 $" GTE_XSTR_(reg1) ", %1\n\tlwc2 $" GTE_XSTR_(reg2) ", %2\n\t.set reorder" : : "m"(mem0), "m"(mem1), "m"(mem2))
#define GTE_LWC2_MEM4(r0, m0, r1, m1, r2, m2, r3, m3) \
    __asm__ volatile (".set noreorder\n\tlwc2 $" GTE_XSTR_(r0) ", %0\n\tlwc2 $" GTE_XSTR_(r1) ", %1\n\tlwc2 $" GTE_XSTR_(r2) ", %2\n\tlwc2 $" GTE_XSTR_(r3) ", %3\n\t.set reorder" : : "m"(m0), "m"(m1), "m"(m2), "m"(m3))
#define GTE_LWC2_MEM6(r0, m0, r1, m1, r2, m2, r3, m3, r4, m4, r5, m5) \
    __asm__ volatile (".set noreorder\n\tlwc2 $" GTE_XSTR_(r0) ", %0\n\tlwc2 $" GTE_XSTR_(r1) ", %1\n\tlwc2 $" GTE_XSTR_(r2) ", %2\n\tlwc2 $" GTE_XSTR_(r3) ", %3\n\tlwc2 $" GTE_XSTR_(r4) ", %4\n\tlwc2 $" GTE_XSTR_(r5) ", %5\n\t.set reorder" : : "m"(m0), "m"(m1), "m"(m2), "m"(m3), "m"(m4), "m"(m5))
#define GTE_SWC2_MEM4(r0, m0, r1, m1, r2, m2, r3, m3) \
    __asm__ volatile (".set noreorder\n\tswc2 $" GTE_XSTR_(r0) ", %0\n\tswc2 $" GTE_XSTR_(r1) ", %1\n\tswc2 $" GTE_XSTR_(r2) ", %2\n\tswc2 $" GTE_XSTR_(r3) ", %3\n\t.set reorder" : "=m"(m0), "=m"(m1), "=m"(m2), "=m"(m3))
#define GTE_SWC2_MEM2(reg0, mem0, reg1, mem1) \
    __asm__ volatile (".set noreorder\n\tswc2 $" GTE_XSTR_(reg0) ", %0\n\tswc2 $" GTE_XSTR_(reg1) ", %1\n\t.set reorder" : "=m"(mem0), "=m"(mem1))
#define GTE_SWC2_MEM3(reg0, mem0, reg1, mem1, reg2, mem2) \
    __asm__ volatile (".set noreorder\n\tswc2 $" GTE_XSTR_(reg0) ", %0\n\tswc2 $" GTE_XSTR_(reg1) ", %1\n\tswc2 $" GTE_XSTR_(reg2) ", %2\n\t.set reorder" : "=m"(mem0), "=m"(mem1), "=m"(mem2))
#define GTE_SWC2_MEM6(r0, m0, r1, m1, r2, m2, r3, m3, r4, m4, r5, m5) \
    __asm__ volatile (".set noreorder\n\tswc2 $" GTE_XSTR_(r0) ", %0\n\tswc2 $" GTE_XSTR_(r1) ", %1\n\tswc2 $" GTE_XSTR_(r2) ", %2\n\tswc2 $" GTE_XSTR_(r3) ", %3\n\tswc2 $" GTE_XSTR_(r4) ", %4\n\tswc2 $" GTE_XSTR_(r5) ", %5\n\t.set reorder" : "=m"(m0), "=m"(m1), "=m"(m2), "=m"(m3), "=m"(m4), "=m"(m5))
#define GTE_LWC2_PTR2(r0, off0, r1, off1, base) \
    __asm__ volatile (".set noreorder\n\tlwc2 $" GTE_XSTR_(r0) ", " GTE_XSTR_(off0) "(%0)\n\tlwc2 $" GTE_XSTR_(r1) ", " GTE_XSTR_(off1) "(%0)\n\t.set reorder" : : "r"(base) : "memory")
#define GTE_LWC2_PTR4(r0, o0, r1, o1, r2, o2, r3, o3, base) \
    __asm__ volatile (".set noreorder\n\tlwc2 $" GTE_XSTR_(r0) ", " GTE_XSTR_(o0) "(%0)\n\tlwc2 $" GTE_XSTR_(r1) ", " GTE_XSTR_(o1) "(%0)\n\tlwc2 $" GTE_XSTR_(r2) ", " GTE_XSTR_(o2) "(%0)\n\tlwc2 $" GTE_XSTR_(r3) ", " GTE_XSTR_(o3) "(%0)\n\t.set reorder" : : "r"(base) : "memory")
#define GTE_LWC2_PTR6(r0, o0, r1, o1, r2, o2, r3, o3, r4, o4, r5, o5, base) \
    __asm__ volatile (".set noreorder\n\tlwc2 $" GTE_XSTR_(r0) ", " GTE_XSTR_(o0) "(%0)\n\tlwc2 $" GTE_XSTR_(r1) ", " GTE_XSTR_(o1) "(%0)\n\tlwc2 $" GTE_XSTR_(r2) ", " GTE_XSTR_(o2) "(%0)\n\tlwc2 $" GTE_XSTR_(r3) ", " GTE_XSTR_(o3) "(%0)\n\tlwc2 $" GTE_XSTR_(r4) ", " GTE_XSTR_(o4) "(%0)\n\tlwc2 $" GTE_XSTR_(r5) ", " GTE_XSTR_(o5) "(%0)\n\t.set reorder" : : "r"(base) : "memory")
#define GTE_LWC2_OFF(reg, off, base) \
    __asm__ volatile (".set push\n\t.set noreorder\n\tlwc2 $" GTE_XSTR_(reg) ", " GTE_XSTR_(off) "(%0)\n\t.set pop" : : "r"(base) : "memory")
#define GTE_LWC2_OFF_NR(reg, off, base) \
    __asm__ volatile (".set push\n\t.set noreorder\n\tlwc2 $" GTE_XSTR_(reg) ", " GTE_XSTR_(off) "(%0)\n\t.set pop" : : "r"(base))
#define GTE_SWC2_OFF(reg, off, base) \
    __asm__ volatile (".set push\n\t.set noreorder\n\tswc2 $" GTE_XSTR_(reg) ", " GTE_XSTR_(off) "(%0)\n\t.set pop" : : "r"(base) : "memory")
#define GTE_SWC2_6(r0, m0, r1, m1, r2, m2, r3, m3, r4, m4, r5, m5) do { \
    GTE_SWC2_OFF(r0, 0, &(m0)); GTE_SWC2_OFF(r1, 0, &(m1)); \
    GTE_SWC2_OFF(r2, 0, &(m2)); GTE_SWC2_OFF(r3, 0, &(m3)); \
    GTE_SWC2_OFF(r4, 0, &(m4)); GTE_SWC2_OFF(r5, 0, &(m5)); \
} while (0)
#define GTE_SWC2_4(r0, m0, r1, m1, r2, m2, r3, m3) do { \
    GTE_SWC2_OFF(r0, 0, &(m0)); GTE_SWC2_OFF(r1, 0, &(m1)); \
    GTE_SWC2_OFF(r2, 0, &(m2)); GTE_SWC2_OFF(r3, 0, &(m3)); \
} while (0)
#define GTE_LWC2_6(r0, m0, r1, m1, r2, m2, r3, m3, r4, m4, r5, m5) do { \
    GTE_LWC2_OFF(r0, 0, &(m0)); GTE_LWC2_OFF(r1, 0, &(m1)); \
    GTE_LWC2_OFF(r2, 0, &(m2)); GTE_LWC2_OFF(r3, 0, &(m3)); \
    GTE_LWC2_OFF(r4, 0, &(m4)); GTE_LWC2_OFF(r5, 0, &(m5)); \
} while (0)
#define GTE_LZC(val, dst) \
    __asm__ volatile ("mtc2 %1, $30; nop; nop; mfc2 %0, $31" : "=r"(dst) : "r"(val))

#define GTE_CTC2_MEM(reg, val) \
    __asm__ volatile ("ctc2 %0, $" GTE_XSTR_(reg) : : "r"(val) : "memory")
#define GTE_CTC2_NR(reg, val) \
    __asm__ volatile (".set noreorder; ctc2 %0, $" GTE_XSTR_(reg) "; .set reorder" : : "r"(val))
#define GTE_MTC2_PLAIN(reg, val) \
    __asm__ volatile ("mtc2 %0, $" GTE_XSTR_(reg) : : "r"(val))
#define GTE_CTC2_ZERO(reg) __asm__ volatile ("ctc2 $0, $" GTE_XSTR_(reg))
#define GTE_GET_CTRL(reg, dst) GTE_CFC2(reg, dst)
#define GTE_GET_FLAG(dst) GTE_CFC2(31, dst)
#define GTE_GET_LZCR(dst) GTE_MFC2(31, dst)
#define GTE_MFC2_NR(reg, dst) \
    __asm__ volatile (".set noreorder; mfc2 %0, $" GTE_XSTR_(reg) "; .set reorder" : "=r"(dst))
#define GTE_MTC2_NR_MEM(reg, val) \
    __asm__ volatile (".set noreorder; mtc2 %0, $" GTE_XSTR_(reg) "; .set reorder" : : "r"(val) : "memory")
#define GTE_SWC2_NR(reg, mem) \
    __asm__ volatile (".set noreorder; swc2 $" GTE_XSTR_(reg) ", %0; .set reorder" : "=m"(mem))
#define GTE_SET_IR0(val) __asm__ volatile ("mtc2 %0, $8" : : "r"(val))
#define GTE_SET_LZCS(val) __asm__ volatile ("mtc2 %0, $30" : : "r"(val))
#define GTE_GET_SXY0(dst) __asm__ volatile ("mfc2 %0, $12" : "=r"(dst))
#define GTE_MVMVA(op) GTE_CMD(op)
#define GTE_GPF0_RAW() GTE_CMD(0x190003d)
#define GTE_GPL0_RAW() GTE_CMD(0x1a0003e)
#define GTE_LWC2_RAW(reg, mem) \
    __asm__ volatile ("lwc2 $" GTE_XSTR_(reg) ", %0" : : "m"(mem))
#define GTE_LWC2_MTC2_MFC2(dst, mem, val) \
    __asm__ volatile (".set noreorder\n\tlwc2 $0, %1\n\tmtc2 %2, $1\n\tmfc2 %0, $24\n\t.set reorder" : "=r"(dst) : "m"(mem), "r"(val))
#define GTE_LWC2_LWC2_MFC2(dst, mem0, mem1) \
    __asm__ volatile (".set noreorder\n\tlwc2 $0, %1\n\tlwc2 $1, %2\n\tmfc2 %0, $24\n\t.set reorder" : "=r"(dst) : "m"(mem0), "m"(mem1))
#define GTE_LWC2_MFC2(reg0, mem0, reg1, dst1) \
    __asm__ volatile (".set noreorder\n\tlwc2 $" GTE_XSTR_(reg0) ", %1\n\tmfc2 %0, $" GTE_XSTR_(reg1) "\n\t.set reorder" : "=r"(dst1) : "m"(mem0))
#define GTE_LWC2_MFC2_2(reg0, mem0, reg1, dst1, reg2, dst2) \
    __asm__ volatile (".set noreorder\n\tlwc2 $" GTE_XSTR_(reg0) ", %2\n\tmfc2 %0, $" GTE_XSTR_(reg1) "\n\tmfc2 %1, $" GTE_XSTR_(reg2) "\n\t.set reorder" : "=r"(dst1), "=r"(dst2) : "m"(mem0))
#define GTE_MTC2_MFC2(reg0, val0, reg1, dst1) \
    __asm__ volatile (".set noreorder\n\tmtc2 %1, $" GTE_XSTR_(reg0) "\n\tmfc2 %0, $" GTE_XSTR_(reg1) "\n\t.set reorder" : "=r"(dst1) : "r"(val0))
#define GTE_MTC2_MTC2_MFC2(dst, reg0, val0, reg1, val1, reg2) \
    __asm__ volatile (".set noreorder\n\tmtc2 %1, $" GTE_XSTR_(reg0) "\n\tmtc2 %2, $" GTE_XSTR_(reg1) "\n\tmfc2 %0, $" GTE_XSTR_(reg2) "\n\t.set reorder" : "=r"(dst) : "r"(val0), "r"(val1))
#define GTE_CTC2_MFC2_3(ctrl_reg, ctrl_val, reg0, dst0, reg1, dst1, reg2, dst2) \
    __asm__ volatile (".set noreorder\n\tctc2 %3, $" GTE_XSTR_(ctrl_reg) "\n\tmfc2 %0, $" GTE_XSTR_(reg0) "\n\tmfc2 %1, $" GTE_XSTR_(reg1) "\n\tmfc2 %2, $" GTE_XSTR_(reg2) "\n\t.set reorder" : "=r"(dst0), "=r"(dst1), "=r"(dst2) : "r"(ctrl_val))
#define GTE_CTC2_3_MFC2_3(c0, v0, c1, v1, c2, v2, r0, d0, r1, d1, r2, d2) \
    __asm__ volatile (".set noreorder\n\tctc2 %3, $" GTE_XSTR_(c0) "\n\tctc2 %4, $" GTE_XSTR_(c1) "\n\tctc2 %5, $" GTE_XSTR_(c2) "\n\tmfc2 %0, $" GTE_XSTR_(r0) "\n\tmfc2 %1, $" GTE_XSTR_(r1) "\n\tmfc2 %2, $" GTE_XSTR_(r2) "\n\t.set reorder" : "=r"(d0), "=r"(d1), "=r"(d2) : "r"(v0), "r"(v1), "r"(v2))
#define GTE_MTC2_2_CMD(r0, v0, r1, v1, op) \
    __asm__ volatile (".set noreorder\n\tmtc2 %0, $" GTE_XSTR_(r0) "\n\tmtc2 %1, $" GTE_XSTR_(r1) "\n\tnop\n\tnop\n\tc2 " GTE_XSTR_(op) "\n\t.set reorder" : : "r"(v0), "r"(v1))
#define GTE_NOP4_CMD(op) \
    __asm__ volatile (".set push\n\t.set noreorder\n\tnop\n\tnop\n\tnop\n\tnop\n\tc2 " GTE_XSTR_(op) "\n\t.set pop")
#define GTE_NOP2_MFC2(reg, dst) \
    __asm__ volatile ("nop; nop; mfc2 %0, $" GTE_XSTR_(reg) : "=r"(dst))
#define GTE_MTC2_MTC2_LWC2_2_MTC2(v0, v1, m0, m1, v2) \
    __asm__ volatile (".set noreorder\n\tmtc2 %0, $6\n\tmtc2 %0, $20\n\tlwc2 $21, %1\n\tlwc2 $22, %2\n\tmtc2 %3, $8\n\t.set reorder" : : "r"(v0), "m"(m0), "m"(m1), "r"(v2))
#define GTE_SWC2_RAW(reg, mem) \
    __asm__ volatile ("swc2 $" GTE_XSTR_(reg) ", %0" : "=m"(mem))
#define GTE_SWC2_NV(reg, mem) \
    __asm__ ("swc2 $" GTE_XSTR_(reg) ", %0" : "=m"(mem))
#define GTE_SWC2_MEM2_PLAIN(r0, m0, r1, m1) \
    __asm__ volatile ("swc2 $" GTE_XSTR_(r0) ", %0\n\tswc2 $" GTE_XSTR_(r1) ", %1" : "=m"(m0), "=m"(m1))
#define GTE_SWC2_MEM4_PLAIN(r0, m0, r1, m1, r2, m2, r3, m3) \
    __asm__ volatile ("swc2 $" GTE_XSTR_(r0) ", %0\n\tswc2 $" GTE_XSTR_(r1) ", %1\n\tswc2 $" GTE_XSTR_(r2) ", %2\n\tswc2 $" GTE_XSTR_(r3) ", %3" : "=m"(m0), "=m"(m1), "=m"(m2), "=m"(m3))
#define GTE_SWC2_MEM6_PLAIN(r0, m0, r1, m1, r2, m2, r3, m3, r4, m4, r5, m5) \
    __asm__ volatile ("swc2 $" GTE_XSTR_(r0) ", %0\n\tswc2 $" GTE_XSTR_(r1) ", %1\n\tswc2 $" GTE_XSTR_(r2) ", %2\n\tswc2 $" GTE_XSTR_(r3) ", %3\n\tswc2 $" GTE_XSTR_(r4) ", %4\n\tswc2 $" GTE_XSTR_(r5) ", %5" : "=m"(m0), "=m"(m1), "=m"(m2), "=m"(m3), "=m"(m4), "=m"(m5))
#define GTE_LWC2_MEM2_PLAIN(r0, m0, r1, m1) \
    __asm__ volatile ("lwc2 $" GTE_XSTR_(r0) ", %0\n\tlwc2 $" GTE_XSTR_(r1) ", %1" : : "m"(m0), "m"(m1))
#define GTE_LWC2_MEM3_PLAIN(r0, m0, r1, m1, r2, m2) \
    __asm__ volatile ("lwc2 $" GTE_XSTR_(r0) ", %0\n\tlwc2 $" GTE_XSTR_(r1) ", %1\n\tlwc2 $" GTE_XSTR_(r2) ", %2" : : "m"(m0), "m"(m1), "m"(m2))
#define GTE_LWC2_PTR3(r0, o0, r1, o1, r2, o2, base) \
    __asm__ volatile (".set noreorder\n\tlwc2 $" GTE_XSTR_(r0) ", " GTE_XSTR_(o0) "(%0)\n\tlwc2 $" GTE_XSTR_(r1) ", " GTE_XSTR_(o1) "(%0)\n\tlwc2 $" GTE_XSTR_(r2) ", " GTE_XSTR_(o2) "(%0)\n\t.set reorder" : : "r"(base) : "memory")
#define GTE_LWC2_PTR2_PLAIN(r0, o0, r1, o1, base) \
    __asm__ volatile ("lwc2 $" GTE_XSTR_(r0) ", " GTE_XSTR_(o0) "(%0)\n\tlwc2 $" GTE_XSTR_(r1) ", " GTE_XSTR_(o1) "(%0)" : : "r"(base))
#define GTE_LWC2_PTR4_NOMEM(r0, o0, r1, o1, r2, o2, r3, o3, base) \
    __asm__ volatile (".set noreorder\n\tlwc2 $" GTE_XSTR_(r0) ", " GTE_XSTR_(o0) "(%0)\n\tlwc2 $" GTE_XSTR_(r1) ", " GTE_XSTR_(o1) "(%0)\n\tlwc2 $" GTE_XSTR_(r2) ", " GTE_XSTR_(o2) "(%0)\n\tlwc2 $" GTE_XSTR_(r3) ", " GTE_XSTR_(o3) "(%0)\n\t.set reorder" : : "r"(base))
#define GTE_LWC2_PTR6_NOMEM(r0, o0, r1, o1, r2, o2, r3, o3, r4, o4, r5, o5, base) \
    __asm__ volatile (".set noreorder\n\tlwc2 $" GTE_XSTR_(r0) ", " GTE_XSTR_(o0) "(%0)\n\tlwc2 $" GTE_XSTR_(r1) ", " GTE_XSTR_(o1) "(%0)\n\tlwc2 $" GTE_XSTR_(r2) ", " GTE_XSTR_(o2) "(%0)\n\tlwc2 $" GTE_XSTR_(r3) ", " GTE_XSTR_(o3) "(%0)\n\tlwc2 $" GTE_XSTR_(r4) ", " GTE_XSTR_(o4) "(%0)\n\tlwc2 $" GTE_XSTR_(r5) ", " GTE_XSTR_(o5) "(%0)\n\t.set reorder" : : "r"(base))
#define GTE_LWC2_TWO_PTRS(r0, r1, base0, r2, r3, base1) \
    __asm__ volatile (".set noreorder\n\tlwc2 $" GTE_XSTR_(r0) ", 0(%0)\n\tlwc2 $" GTE_XSTR_(r1) ", 4(%0)\n\tlwc2 $" GTE_XSTR_(r2) ", 0(%1)\n\tlwc2 $" GTE_XSTR_(r3) ", 4(%1)\n\t.set reorder" : : "r"(base0), "r"(base1))
#define GTE_LWC2_MTC2_NR(r0, m0, r1, v1) \
    __asm__ volatile (".set noreorder\n\tlwc2 $" GTE_XSTR_(r0) ", %0\n\tmtc2 %1, $" GTE_XSTR_(r1) "\n\t.set reorder" : : "m"(m0), "r"(v1))
#define GTE_LWC2_OFF_MTC2_NR(r0, off0, ptr, r1, v1) \
    __asm__ volatile (".set noreorder\n\tlwc2 $" GTE_XSTR_(r0) ", " GTE_XSTR_(off0) "(%0)\n\tmtc2 %1, $" GTE_XSTR_(r1) "\n\t.set reorder" : : "r"(ptr), "r"(v1))
#define GTE_LWC2_OFF_CFC2_MFC2_NR(r0, off0, ptr, c1, d1, r2, d2) \
    __asm__ volatile (".set noreorder\n\tlwc2 $" GTE_XSTR_(r0) ", " GTE_XSTR_(off0) "(%2)\n\tcfc2 %0, $" GTE_XSTR_(c1) "\n\tmfc2 %1, $" GTE_XSTR_(r2) "\n\t.set reorder" : "=r"(d1), "=r"(d2) : "r"(ptr))
#define GTE_LWC2_OFF_MFC2_2_NR(r0, off0, ptr, r1, d1, r2, d2) \
    __asm__ volatile (".set noreorder\n\tlwc2 $" GTE_XSTR_(r0) ", " GTE_XSTR_(off0) "(%2)\n\tmfc2 %0, $" GTE_XSTR_(r1) "\n\tmfc2 %1, $" GTE_XSTR_(r2) "\n\t.set reorder" : "=r"(d1), "=r"(d2) : "r"(ptr))
#define GTE_MFC2_3_PLAIN(r0, d0, r1, d1, r2, d2) \
    __asm__ volatile ("mfc2 %0, $" GTE_XSTR_(r0) "\n\tmfc2 %1, $" GTE_XSTR_(r1) "\n\tmfc2 %2, $" GTE_XSTR_(r2) : "=r"(d0), "=r"(d1), "=r"(d2))
#define GTE_CTC2_3_PLAIN(c0, v0, c1, v1, c2, v2) \
    __asm__ volatile ("ctc2 %0, $" GTE_XSTR_(c0) "\n\tctc2 %1, $" GTE_XSTR_(c1) "\n\tctc2 %2, $" GTE_XSTR_(c2) : : "r"(v0), "r"(v1), "r"(v2))
#define GTE_CTC2_NR_PUSH(c0, v0) \
    __asm__ volatile (".set push\n\t.set noreorder\n\tctc2 %0, $" GTE_XSTR_(c0) "\n\t.set pop" : : "r"(v0))
#define GTE_CTC2_SAME3_PUSH(c0, c1, c2, val) \
    __asm__ volatile (".set push\n\t.set noreorder\n\tctc2 %0, $" GTE_XSTR_(c0) "\n\tctc2 %0, $" GTE_XSTR_(c1) "\n\tctc2 %0, $" GTE_XSTR_(c2) "\n\t.set pop" : : "r"(val))
#define GTE_MTC2_PAIR_OUT(r0, v0, r1, v1_inout) \
    __asm__ volatile (".set noreorder; mtc2 %1, $" GTE_XSTR_(r0) "; mtc2 %0, $" GTE_XSTR_(r1) "; .set reorder" : "=r"(v1_inout) : "r"(v0), "0"(v1_inout))
#define GTE_MTC2_SAME2_CMD(r0, r1, val, op) \
    __asm__ volatile (".set noreorder\n\tmtc2 %0, $" GTE_XSTR_(r0) "\n\tmtc2 %0, $" GTE_XSTR_(r1) "\n\tnop\n\tnop\n\tc2 " GTE_XSTR_(op) "\n\t.set reorder" : : "r"(val))
#define GTE_MTC2_SPLIT_PAIR(r0, v0, r1, v1) { \
    __asm__ volatile (".set noreorder\n\tmtc2 %0, $" GTE_XSTR_(r0) : : "r"(v0)); \
    __asm__ volatile ("mtc2 %0, $" GTE_XSTR_(r1) "\n\t.set reorder" : : "r"(v1)); \
}
#define GTE_MTC2_2_CTC2_2_SAME_PUSH(m0, m1, c0, c1, val) \
    __asm__ volatile (".set push\n\t.set noreorder\n\tmtc2 %0, $" GTE_XSTR_(m0) "\n\tmtc2 %0, $" GTE_XSTR_(m1) "\n\tctc2 %0, $" GTE_XSTR_(c0) "\n\tctc2 %0, $" GTE_XSTR_(c1) "\n\t.set pop" : : "r"(val))
#define GTE_NOP3_CMD(op) \
    __asm__ volatile (".set push\n\t.set noreorder\n\tnop\n\tnop\n\tnop\n\tc2 " GTE_XSTR_(op) "\n\t.set pop")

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
#define GTE_LOAD_MAT5_NR4(arr, c0, c1, c2, c3, c4) { \
    int _mat0 = (arr)[0]; \
    int _mat1 = (arr)[1]; \
    GTE_CTC2_MEM(c0, _mat0); \
    _mat0 = (arr)[2]; \
    GTE_CTC2(c1, _mat1); \
    _mat1 = (arr)[3]; \
    GTE_CTC2(c2, _mat0); \
    _mat0 = (arr)[4]; \
    GTE_CTC2(c3, _mat1); \
    GTE_CTC2_NR(c4, _mat0); \
}
#define GTE_LOAD_VEC3(arr, c0, c1, c2) { \
    int _vec0 = (arr)[0]; \
    int _vec1 = (arr)[1]; \
    GTE_CTC2_MEM(c0, _vec0); \
    _vec0 = (arr)[2]; \
    GTE_CTC2(c1, _vec1); \
    GTE_CTC2(c2, _vec0); \
}

#endif
