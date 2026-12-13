#ifndef SPU_VOICE_H
#define SPU_VOICE_H

/* PS1 SPU hardware voice register block (0x1f801c00, 16 bytes per voice). */
typedef struct {
    short vol_l;
    short vol_r;
    unsigned short pitch;
    unsigned short ssa;
    unsigned short adsr1;
    unsigned short adsr2;
    unsigned short envx;
    unsigned short rpt;
} SpuVoiceReg;

/* SPU voice driver descriptors and per-voice state. */
struct VolPair {
    short l;
    short r;
};

struct VoiceDesc {
    struct VolPair vol;
    unsigned short pitch;
    unsigned short ssa;
    unsigned int adsr;
    unsigned short length;
    unsigned char prio;
    unsigned char rev;
};

struct Voice {
    unsigned char active;
    unsigned char playing;
    unsigned char keyon;
    unsigned char prio;
    unsigned char lock;
    unsigned char dirty;
    unsigned char trig;
    unsigned char stop;
    union {
        struct VolPair channels;
        unsigned int word;
    } vol;
    unsigned short pitch;
    unsigned short ssa;
    unsigned short adsr1;
    unsigned short adsr2;
    signed char *handle;
    unsigned int age;
    unsigned int timer;
    unsigned int elapsed;
    unsigned char rev;
    unsigned char pad_25[3];
};

struct SpuVoiceState {
    unsigned char last_voice;
    unsigned char reverb_configured;
    unsigned char dirty_rev;
    unsigned char before_rate_padding;
    short rate;
    short scale; /* rate / 60, with 8 fractional bits */
    struct Voice voices[24];
};

struct SpuVoiceReg {
    unsigned short vol_l;
    unsigned short vol_r;
    unsigned short pitch;
    unsigned short ssa;
    unsigned short adsr1;
    unsigned short adsr2;
    unsigned short envx;
    unsigned short rpt;
};

/* Memory-mapped PS1 SPU register bank at 0x1F801C00. */
struct SpuRegs {
    struct SpuVoiceReg v[24];
    unsigned short mvol_l;
    unsigned short mvol_r;
    unsigned short rvol_l;
    unsigned short rvol_r;
    unsigned short kon_lo;
    unsigned short kon_hi;
    unsigned short koff_lo;
    unsigned short koff_hi;
    unsigned short pmon_lo;
    unsigned short pmon_hi;
    unsigned short non_lo;
    unsigned short non_hi;
    unsigned short eon_lo;
    unsigned short eon_hi;
    unsigned short endx_lo;
    unsigned short endx_hi;
    unsigned short reserved_d0;
    unsigned short reverb_work_base;
    unsigned short irq_addr;
    unsigned short transfer_addr;
    unsigned short transfer_fifo;
    unsigned short cnt;
};

struct VoiceParam {
    struct VolPair vol;
    unsigned short pitch;
    unsigned short ssa;
    unsigned int adsr;
    unsigned short adsr1;
    unsigned char prio;
    unsigned char rev;
};

#endif
