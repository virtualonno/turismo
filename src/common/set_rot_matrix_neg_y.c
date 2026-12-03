/* Loads the GTE rotation matrix (control registers 0-4) from a packed MATRIX
   with its second row negated. */
void set_rot_matrix_neg_y(unsigned int *m)
{
    unsigned int w1 = m[1];
    unsigned int w2;
    unsigned int hi;
    unsigned int lo;

    __asm__ volatile ("ctc2 %0, $0" : : "r"(m[0]));
    w1 ^= 0xffff0000;
    w1 += 0x10000;
    __asm__ volatile ("ctc2 %0, $1" : : "r"(w1));
    w2 = m[2];
    hi = (-(w2 >> 16)) << 16;
    lo = w2;
    w2 = w2 & 0xffff;
    w2 = (-w2) & 0xffff;
    lo = w2 | hi;
    __asm__ volatile ("ctc2 %0, $2" : : "r"(lo));
    w1 = m[4];
    __asm__ volatile ("ctc2 %0, $3" : : "r"(m[3]));
    __asm__ volatile ("ctc2 %0, $4" : : "r"(w1));
}
