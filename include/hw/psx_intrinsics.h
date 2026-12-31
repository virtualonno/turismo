/*
 * MIPS R3000A and PlayStation BIOS low-level hardware intrinsics.
 */
#ifndef PSX_INTRINSICS_H
#define PSX_INTRINSICS_H

#define PSX_STR_(x)             #x
#define PSX_XSTR_(x)            PSX_STR_(x)

#define PSX_ADD_TRAP(dst, a, b) \
    __asm__ volatile ("add %0, %1, %2" : "=r"(dst) : "r"(a), "0"(b))
#define PSX_SUB_TRAP(dst, a, b) \
    __asm__ volatile ("sub %0, %1, %2" : "=r"(dst) : "r"(a), "0"(b))
#define PSX_SUB_TRAP_LHS(dst, a, b) \
    __asm__ volatile ("sub %0, %1, %2" : "=r"(dst) : "0"(a), "r"(b))
#define PSX_ADDI_TRAP(dst, a, imm) \
    __asm__ volatile ("addi %0, %0, " PSX_XSTR_(imm) : "=r"(dst) : "0"(a))
#define PSX_UMUL_HILO(hi, lo, a, b) \
    __asm__ volatile ("multu %2, %3" : "=l"(lo), "=h"(hi) : "d"(a), "d"(b))

/* Sample the live MIPS return-address register ($ra / $31) for diagnostics.
 * NOTE: this reads whatever is currently in $31 at the expansion point; it
 * equals the function's incoming return address only before any call clobbers $31. */
#define PSX_GET_RETURN_ADDRESS(dst) \
    __asm__ volatile ("move %0, $31" : "=r"(dst))

/* Direct PS1 kernel BIOS A0/B0/C0 selector setup ($t1/$9 = function id).
 * NOTE: these macros ONLY load the selector register $9; the caller must load
 * the BIOS table vector (e.g. PSX_BIOS_A0_ADDR) into $10 ($t2) and invoke it
 * through a function pointer so the call itself supplies call clobbers. */
#define PSX_BIOS_A0_ADDR        0xA0
#define PSX_BIOS_A0_EXEC        0x43
#define PSX_SET_BIOS_CALL(id) \
    __asm__ volatile ("li $9, " PSX_XSTR_(id) : : : "$9")
#define PSX_SET_BIOS_CALL_A0_43() \
    PSX_SET_BIOS_CALL(PSX_BIOS_A0_EXEC)

/* Asynchronous signed 32-bit MIPS hardware division/multiplication overlapped
 * with CPU/GTE work; collect results with MIPS_MFLO / MIPS_MFHI.
 * - MIPS_DIV_START uses the 3-operand `div $0, a, b` form to suppress the
 *   divide-by-zero trap expansion (unchecked signed division).
 * - MIPS_MULT issues signed `mult a, b` (same asynchronous HI/LO protocol).
 * - HI/LO LIFETIME CONTRACT: there is no implicit dataflow link between
 *   producer and consumer. No intervening multiply, divide, 64-bit arithmetic,
 *   or function call may execute before MIPS_MFLO / MIPS_MFHI collects HI/LO. */
#define MIPS_DIV_START(a, b) \
    __asm__ volatile ("div $0, %0, %1" : : "r"(a), "r"(b) : "hi", "lo")
#define MIPS_MULT(a, b) \
    __asm__ volatile ("mult %0, %1" : : "r"(a), "r"(b) : "hi", "lo")
#define MIPS_MFLO(q) \
    __asm__ volatile ("mflo %0" : "=r"(q))
#define MIPS_MFHI(h) \
    __asm__ volatile ("mfhi %0" : "=r"(h))

/* Unaligned little-endian 32-bit word load/store primitives (MIPS lwl/lwr/swl/swr).
 * - PsxUnalignedU32 gives the memory operand 1-byte alignment without a
 *   word-alignment assumption while keeping SImode scheduling intact (no whole-
 *   memory barrier). Callers must pass side-effect-free ptr/base expressions.
 * - PSX_LOAD_UNALIGNED32 / PSX_LOAD_UNALIGNED32_OFF / PSX_LOAD_UNALIGNED32_LR
 *   mark dst early-clobber (`=&r`) so dst cannot overlap the base register.
 * - PSX_LWR is an OUTPUT-ONLY first-half load (`=r`): it carries no dependency
 *   on prior bytes in dst and is valid ONLY to start a fresh register value
 *   whose fetched low byte(s) are used alone or completed by PSX_LWL.
 * - PSX_LWL ties `"0"(dst)` to merge upper bytes into a register already
 *   seeded by PSX_LWR. */
typedef struct {
    unsigned int word __attribute__((packed));
} PsxUnalignedU32;

#define PSX_LOAD_UNALIGNED32(dst, ptr) \
    __asm__ volatile ("lwl %0, 3(%1)\n\tlwr %0, 0(%1)" \
        : "=&r"(dst) : "r"(ptr), "m"(*(const PsxUnalignedU32 *)(const void *)(ptr)))
#define PSX_LOAD_UNALIGNED32_OFF(dst, base, off_hi, off_lo) \
    __asm__ volatile ("lwl %0, " PSX_XSTR_(off_hi) "(%1)\n\tlwr %0, " PSX_XSTR_(off_lo) "(%1)" \
        : "=&r"(dst) : "r"(base), "m"(*(const PsxUnalignedU32 *)(const void *)((const char *)(base) + (off_lo))))
#define PSX_LWR(dst, ptr, off) \
    __asm__ volatile ("lwr %0, " PSX_XSTR_(off) "(%1)" \
        : "=r"(dst) : "r"(ptr) : "memory")
#define PSX_LWL_OFF(dst, ptr, off) \
    __asm__ volatile ("lwl %0, " PSX_XSTR_(off) "(%2)" \
        : "=r"(dst) : "0"(dst), "r"(ptr) : "memory")
#define PSX_LWL(dst, ptr, off) PSX_LWL_OFF(dst, ptr, off)
#define PSX_READ_U32_UNALIGNED(dst, base, off) \
    __asm__ volatile ("lwl %0, " PSX_XSTR_(off) "(%1)" : "=r"(dst) : "r"(base))
#define PSX_WRITE_U32_UNALIGNED(val, base, off) \
    __asm__ volatile ("swl %0, " PSX_XSTR_(off) "(%1)" : : "r"(val), "r"(base) : "memory")
#define PSX_WRITE_U32_UNALIGNED_FIELD(val, object, field, off) \
    __asm__ volatile ("swl %0, " PSX_XSTR_(off) "(%1)" : : "r"(val), "r"(&(object)->field) : "memory")
#define PSX_WRITE_U32_UNALIGNED_OBJECT(val, object, off) \
    PSX_WRITE_U32_UNALIGNED_MEM(val, ((char *)(object))[off])
#define PSX_WRITE_U32_UNALIGNED_MEM(val, mem) \
    __asm__ volatile ("swl %0, %1" : : "r"(val), "m"(mem) : "memory")
#define PSX_WRITE_U32_UNALIGNED_ADDR(val, mem, ptr) \
    __asm__ volatile ("swl %1, 0(%2)" : "=m"(mem) : "r"(val), "r"(ptr))
#define PSX_LINK_U32_UNALIGNED(next, read_base, value, value_base, next_base) \
    __asm__ volatile ("lwl %0, 0(%1)\n\tswl %2, 2(%3)\n\tswl %0, 2(%4)" \
        : "=r"(next) : "r"(read_base), "r"(value), "r"(value_base), "r"(next_base) : "memory")
#define PSX_LOAD_UNALIGNED32_LR(dst, ptr) \
    __asm__ volatile ("lwr %0, 0(%1)\n\tlwl %0, 3(%1)" \
        : "=&r"(dst) : "r"(ptr), "m"(*(const PsxUnalignedU32 *)(const void *)(ptr)))
#define PSX_STORE_UNALIGNED32(val, ptr) \
    __asm__ volatile ("swr %0, 0(%1)\n\tswl %0, 3(%1)" : : "r"(val), "r"(ptr) : "memory")
#define PSX_SWR(val, ptr, off) \
    __asm__ volatile ("swr %0, " PSX_XSTR_(off) "(%1)" : : "r"(val), "r"(ptr) : "memory")
#define PSX_SWL_OFF(val, ptr, off) \
    __asm__ volatile ("swl %0, " PSX_XSTR_(off) "(%1)" : : "r"(val), "r"(ptr) : "memory")
#define PSX_SWL_MEM(val, mem) \
    __asm__ volatile ("swl %1, %0" : "=m"(mem) : "r"(val) : "memory")
#define PSX_SWL(val, ptr, off) PSX_SWL_OFF(val, ptr, off)

/* MIPS R3000A and GPU ordering-table inline primitives. */
#define PSX_OT_LINK_RAW(tmp, ot, p_shifted, p) \
    __asm__ volatile ( \
        "lwl %0, 2(%1)\n\tswl %2, 2(%1)\n\tswl %0, 2(%3)" \
        : "=&r"(tmp) \
        : "r"(ot), "r"(p_shifted), "r"(p) \
        : "memory")
#define PSX_OT_LOAD_MEM(dst, ot) __asm__ volatile ("lwl %0, 2(%1)" : "=r"(dst) : "r"(ot) : "memory")
#define PSX_OT_LOAD_TAG_NV(dst, ot, tag) __asm__ ("lwl %0, 2(%1)" : "=r"(dst) : "r"(ot), "m"(tag))
#define PSX_OT_STORE_MEM_NV(slot, val) __asm__ ("swl %1, %0" : "=m"(slot) : "r"(val))
#define PSX_OT_STORE_TAG_NV(tag, val, ot) __asm__ ("swl %1, 2(%2)" : "=m"(tag) : "r"(val), "r"(ot))
#define PSX_OT_STORE_TAG(tag, val, ot) __asm__ volatile ("swl %1, 2(%2)" : "=m"(tag) : "r"(val), "r"(ot))

/* Repository-defined R3000A and GPU ordering-table inline primitives. */
#define PSX_OT_LOAD_MEM_RAW(dst, slot) __asm__ volatile ("lwl %0, %1" : "=r"(dst) : "m"(slot))

#endif /* PSX_INTRINSICS_H */
