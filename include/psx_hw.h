/* PlayStation hardware registers the Runtime Library modules use. */
#ifndef PSX_HW_H
#define PSX_HW_H

#include <sys/types.h>

/* PlayStation 1 KiB fast scratchpad RAM (D-cache mapped). */
#define PSX_SCRATCHPAD_ADDR     0x1f800000

#define INTR_STAT_ADDR          0x1f801070
#define INTR_MASK_ADDR          0x1f801074

/* Interrupt numbers: bits of the status and mask registers. */
#define PSX_IRQ_VBLANK          0
#define PSX_IRQ_GPU             1
#define PSX_IRQ_CDROM           2
#define PSX_IRQ_DMA             3
#define PSX_IRQ_RCNT0           4
#define PSX_IRQ_RCNT1           5
#define PSX_IRQ_RCNT2           6
#define PSX_IRQ_PAD_MEMCARD     7
#define PSX_IRQ_SIO             8
#define PSX_IRQ_SPU             9
#define PSX_IRQ_PIO             10
#define PSX_IRQ_COUNT           11

#define INTR_BIT(irq)           (1 << (irq))
#define INTR_MASK_VBLANK        INTR_BIT(PSX_IRQ_VBLANK)
#define INTR_MASK_GPU           INTR_BIT(PSX_IRQ_GPU)
#define INTR_MASK_CDROM         INTR_BIT(PSX_IRQ_CDROM)
#define INTR_MASK_DMA           INTR_BIT(PSX_IRQ_DMA)
#define INTR_MASK_RCNT0         INTR_BIT(PSX_IRQ_RCNT0)
#define INTR_MASK_RCNT1         INTR_BIT(PSX_IRQ_RCNT1)
#define INTR_MASK_RCNT2         INTR_BIT(PSX_IRQ_RCNT2)
#define INTR_MASK_PAD_MEMCARD   INTR_BIT(PSX_IRQ_PAD_MEMCARD)
#define INTR_MASK_SIO           INTR_BIT(PSX_IRQ_SIO)
#define INTR_MASK_SPU           INTR_BIT(PSX_IRQ_SPU)
#define INTR_MASK_PIO           INTR_BIT(PSX_IRQ_PIO)

struct IntrReg {
    u_long stat;
    u_long mask;
};

/* The controller and memory card port (SIO0). */
#define SIO0_REG_BASE           0x1f801040

struct Sio0Reg {
    u_long data;
    u_short status;
    u_short unused0;            /* nothing reads or writes unused0 and unused1 */
    u_short mode;
    u_short control;
    u_short unused1;
    u_short baud;
};

/* The link cable port (SIO1). */
#define SIO1_REG_BASE           0x1f801050

struct Sio1Reg {
    u_char data;
    u_char unused0[3];          /* nothing reads or writes unused0..unused2 */
    u_short status;
    u_short unused1;
    u_short mode;
    u_short control;
    u_short unused2;
    u_short baud;
};

/* DMA channels: registers MADR, BCR, CHCR at 16-byte steps from 0x1f801080. */
#define DMA_MDEC_IN             0
#define DMA_MDEC_OUT            1
#define DMA_GPU                 2
#define DMA_CDROM               3
#define DMA_SPU                 4
#define DMA_PIO                 5
#define DMA_OTC                 6
#define DMA_CH_COUNT            7

#define DMA0_MADR_ADDR          0x1f801080
#define DMA0_BCR_ADDR           0x1f801084
#define DMA0_CHCR_ADDR          0x1f801088
#define DMA1_MADR_ADDR          0x1f801090
#define DMA1_BCR_ADDR           0x1f801094
#define DMA1_CHCR_ADDR          0x1f801098
#define DMA2_MADR_ADDR          0x1f8010a0
#define DMA2_BCR_ADDR           0x1f8010a4
#define DMA2_CHCR_ADDR          0x1f8010a8
#define DMA3_MADR_ADDR          0x1f8010b0
#define DMA3_BCR_ADDR           0x1f8010b4
#define DMA3_CHCR_ADDR          0x1f8010b8
#define DMA4_MADR_ADDR          0x1f8010c0
#define DMA4_BCR_ADDR           0x1f8010c4
#define DMA4_CHCR_ADDR          0x1f8010c8
#define DMA_DPCR_ADDR           0x1f8010f0
#define DMA_DICR_ADDR           0x1f8010f4

#define DMA_BCR_COUNT_SHIFT     16
#define DMA_CHCR_BUSY_SHIFT     24
#define DMA_CHCR_BUSY           0x01000000

/* DPCR: 4 bits per channel, a priority 0..7 and bit 3 to enable. */
#define DMA_DPCR_INIT           0x33333333 /* every channel disabled, priority 3 */
#define DMA_DPCR_DISABLE_MASK   0x77777777

/* One channel's 16 bytes from DMA0_MADR_ADDR + 16 * channel. */
struct DmaChReg {
    u_long madr;
    u_long bcr;
    u_long chcr;
    u_long unused;              /* nothing reads or writes it */
};

/* DICR: bits 24..30 are the channels' interrupt flags, cleared by writing 1. */
#define DICR_BUS_ERROR          0x8000
#define DICR_IRQ_EN_SHIFT       16
#define DICR_MASTER_EN          0x800000
#define DICR_CTRL_MASK          0xffffff
#define DICR_IRQ_FLAG_SHIFT     24
#define DICR_IRQ_FLAG_MASK      0x7f
#define DICR_MASTER_FLAG        0x80000000
#define DICR_FLAG_MASK          0xff000000

/* Root counters 0..2: count, mode and target at 16-byte steps from 0x1f801100. */
#define RCNT_REG_BASE           0x1f801100
#define RCNT0_COUNT_ADDR        0x1f801100
#define RCNT0_MODE_ADDR         0x1f801104
#define RCNT0_TARGET_ADDR       0x1f801108
#define RCNT1_COUNT_ADDR        0x1f801110
#define RCNT1_MODE_ADDR         0x1f801114
#define RCNT1_TARGET_ADDR       0x1f801118
#define RCNT2_COUNT_ADDR        0x1f801120
#define RCNT2_MODE_ADDR         0x1f801124
#define RCNT2_TARGET_ADDR       0x1f801128

#define RCNT_HW_COUNT           3
#define RCNT_VBLANK             3
#define RCNT_COUNT              4
#define RCNT_INDEX_MASK         0xffff

#define RCNT_MODE_SYNC_ENABLE       0x0001
#define RCNT_MODE_SYNC_WAIT_VBLANK  0x0006 /* with SYNC_ENABLE, on counter 1:
                                              wait for the first VBLANK, then count freely */
#define RCNT_MODE_RESET_TARGET      0x0008
#define RCNT_MODE_TARGET_IRQ        0x0010
#define RCNT_MODE_OVERFLOW_IRQ      0x0020 /* at 0xffff */
#define RCNT_MODE_REPEAT_IRQ        0x0040
#define RCNT_MODE_TOGGLE_IRQ        0x0080
#define RCNT_MODE_EXT_CLOCK         0x0100 /* dot clock on counter 0, HBLANK on counter 1 */
#define RCNT_MODE_DIV8_CLOCK        0x0200 /* system clock / 8, counter 2 */

/* One counter's 16 bytes; each register is the low half of its word. */
struct RCntReg {
    u_short count;
    u_short unused0;            /* nothing reads or writes unused0..unused3 */
    u_short mode;
    u_short unused1;
    u_short target;
    u_short unused2;
    u_long unused3;
};

#define CDROM_REG0_ADDR         0x1f801800
#define CDROM_REG1_ADDR         0x1f801801
#define CDROM_REG2_ADDR         0x1f801802
#define CDROM_REG3_ADDR         0x1f801803

#define GPU_DATA_ADDR           0x1f801810
#define GPU_STATUS_ADDR         0x1f801814

/* GPU status bits */
#define GPUSTAT_VRES_480        0x00080000
#define GPUSTAT_INTERLACE_FIELD 0x80000000

#define MDEC_DATA_ADDR          0x1f801820
#define MDEC_STAT_ADDR          0x1f801824

/* SPU registers (0x1f801c00..0x1f801dff, 16 bits each) and the SPU's bus delay register. */
#define SPU_REG_BASE            0x1f801c00
#define SPU_REVERB_REG_BASE     0x1f801dc0
#define SPU_DELAY_ADDR          0x1f801014

/* SPU sound RAM, in bytes. */
#define SPU_RAM_SIZE            0x80000

/* Voice n's registers start at halfword n * SPU_VREG_COUNT from SPU_REG_BASE. */
#define SPU_VOICE_COUNT         24
#define SPU_VREG_COUNT          8
#define SPU_VREG_VOL_L          0
#define SPU_VREG_VOL_R          1
#define SPU_VREG_PITCH          2
#define SPU_VREG_START_ADDR     3
#define SPU_VREG_ADSR1          4
#define SPU_VREG_ADSR2          5
#define SPU_VREG_ENVX           6

/* Halfword offsets from SPU_REG_BASE; a _L/_H pair holds voices 0..15 and 16..23. */
#define SPU_REG_MVOL_L          0xc0
#define SPU_REG_MVOL_R          0xc1
#define SPU_REG_RVOL_L          0xc2
#define SPU_REG_RVOL_R          0xc3
#define SPU_REG_KON_L           0xc4
#define SPU_REG_KON_H           0xc5
#define SPU_REG_KOFF_L          0xc6
#define SPU_REG_KOFF_H          0xc7
#define SPU_REG_PMON_L          0xc8
#define SPU_REG_PMON_H          0xc9
#define SPU_REG_NON_L           0xca
#define SPU_REG_NON_H           0xcb
#define SPU_REG_EON_L           0xcc
#define SPU_REG_EON_H           0xcd
#define SPU_REG_MBASE           0xd1
#define SPU_REG_TSA             0xd3
#define SPU_REG_DATA            0xd4
#define SPU_REG_SPUCNT          0xd5
#define SPU_REG_TCTRL           0xd6
#define SPU_REG_SPUSTAT         0xd7
#define SPU_REG_CDVOL_L         0xd8
#define SPU_REG_CDVOL_R         0xd9
#define SPU_REG_EXTVOL_L        0xda
#define SPU_REG_EXTVOL_R        0xdb

#define SPUCNT_CD_MIX           0x0001
#define SPUCNT_EXT_MIX          0x0002
#define SPUCNT_CD_REVERB        0x0004
#define SPUCNT_EXT_REVERB       0x0008
#define SPUCNT_TRANS_MASK       0x0030
#define SPUCNT_TRANS_IO         0x0010
#define SPUCNT_TRANS_DMAW       0x0020
#define SPUCNT_TRANS_DMAR       0x0030
#define SPUCNT_REVERB_SHIFT     7
#define SPUCNT_REVERB_ENABLE    0x0080
#define SPUCNT_NOISE_CLK_SHIFT  8
#define SPUCNT_NOISE_CLK_MASK   0x3f
#define SPUCNT_NOISE_CLK_BITS   (SPUCNT_NOISE_CLK_MASK << SPUCNT_NOISE_CLK_SHIFT)
#define SPUCNT_UNMUTE           0x4000
#define SPUCNT_ENABLE           0x8000
/* SPUSTAT bits 0..10: current mode echo (0..5), IRQ (6), DMA req (7..9),
 * and bit 10 data transfer busy (set during manual I/O or DMA transfers). */
#define SPUSTAT_MASK                0x07ff
#define SPUSTAT_DATA_TRANSFER_BUSY  0x0400
#define SPUSTAT_DMA_BUSY            SPUSTAT_DATA_TRANSFER_BUSY

/*
 * MIPS R3000A and PlayStation BIOS low-level hardware intrinsics.
 */

#define PSX_STR_(x)             #x
#define PSX_XSTR_(x)            PSX_STR_(x)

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
#ifndef MIPS_DIV_START
#define MIPS_DIV_START(a, b) \
    __asm__ volatile ("div $0, %0, %1" : : "r"(a), "r"(b) : "hi", "lo")
#define MIPS_MULT(a, b) \
    __asm__ volatile ("mult %0, %1" : : "r"(a), "r"(b) : "hi", "lo")
#define MIPS_MFLO(q) \
    __asm__ volatile ("mflo %0" : "=r"(q))
#define MIPS_MFHI(h) \
    __asm__ volatile ("mfhi %0" : "=r"(h))
#endif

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
#define PSX_LWL(dst, ptr, off) \
    __asm__ volatile ("lwl %0, " PSX_XSTR_(off) "(%2)" \
        : "=r"(dst) : "0"(dst), "r"(ptr) : "memory")
#define PSX_LOAD_UNALIGNED32_LR(dst, ptr) \
    __asm__ volatile ("lwr %0, 0(%1)\n\tlwl %0, 3(%1)" \
        : "=&r"(dst) : "r"(ptr), "m"(*(const PsxUnalignedU32 *)(const void *)(ptr)))
#define PSX_STORE_UNALIGNED32(val, ptr) \
    __asm__ volatile ("swr %0, 0(%1)\n\tswl %0, 3(%1)" : : "r"(val), "r"(ptr) : "memory")
#define PSX_SWR(val, ptr, off) \
    __asm__ volatile ("swr %0, " PSX_XSTR_(off) "(%1)" : : "r"(val), "r"(ptr) : "memory")
#define PSX_SWL(val, ptr, off) \
    __asm__ volatile ("swl %0, " PSX_XSTR_(off) "(%1)" : : "r"(val), "r"(ptr) : "memory")

#endif /* PSX_HW_H */
