void gte_set_rot_neg_y(unsigned int *mat)
{
    unsigned int mask = 0xffff0000;
    unsigned int add = 0x10000;
    unsigned int w2 = mat[2];
    unsigned int w1 = mat[1];
    unsigned int w0 = mat[0];
    unsigned int w3 = mat[3];
    unsigned int w4 = mat[4];

    w2 = -w2;
    w1 = (w1 ^ mask) + add;
    if ((w2 & 0xffff) != 0) {
        w2 += add;
    }
    __asm__ volatile ("ctc2 %0, $0" : : "r"(w0));
    __asm__ volatile ("ctc2 %0, $1" : : "r"(w1));
    __asm__ volatile ("ctc2 %0, $2" : : "r"(w2));
    __asm__ volatile ("ctc2 %0, $3" : : "r"(w3));
    __asm__ volatile ("ctc2 %0, $4" : : "r"(w4));
}

void gte_load_clip_planes(unsigned int *ctx)
{
    volatile unsigned int *p = ctx;
    unsigned int w0, w1;

    w0 = p[29];
    w1 = p[30];
    __asm__ volatile ("ctc2 %0, $8" : : "r"(w0));
    w0 = p[31];
    __asm__ volatile ("ctc2 %0, $9" : : "r"(w1));
    w1 = p[32];
    __asm__ volatile ("ctc2 %0, $10" : : "r"(w0));
    w0 = p[33];
    __asm__ volatile ("ctc2 %0, $11" : : "r"(w1));
    __asm__ volatile ("ctc2 %0, $12" : : "r"(w0));

    w0 = p[34];
    w1 = p[35];
    __asm__ volatile ("ctc2 %0, $16" : : "r"(w0));
    w0 = p[36];
    __asm__ volatile ("ctc2 %0, $17" : : "r"(w1));
    w1 = p[37];
    __asm__ volatile ("ctc2 %0, $18" : : "r"(w0));
    w0 = p[38];
    __asm__ volatile ("ctc2 %0, $19" : : "r"(w1));
    __asm__ volatile ("ctc2 %0, $20" : : "r"(w0));
}
