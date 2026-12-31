void matrix_mul(short *dst_in, const int *lhs_in, int *rhs_in)
{
    short *dst = (short *)dst_in;
    int *rhs = (int *)rhs_in;
    unsigned int w0, w1, w2, w3, w4;
    int c0x, c0y, c0z;
    int c1x, c1y, c1z;
    int c2x, c2y, c2z;

    GTE_LOAD_MAT5((const int *)lhs_in, 0, 1, 2, 3, 4);

    w0 = rhs[0];
    w3 = rhs[3];
    w1 = rhs[1];
    GTE_MTC2_PAIR(0, (w0 & 0xffff) | (w1 & 0xffff0000), 1, w3);
    GTE_RTV0();

    w0 >>= 16;
    w2 = rhs[2];
    w3 >>= 16;
    w0 |= w2 << 16;
    GTE_MFC2(9, c0x);
    GTE_MFC2(10, c0y);
    GTE_MFC2(11, c0z);
    GTE_MTC2_PAIR(0, w0, 1, w3);
    GTE_RTV0();

    w0 = w1 & 0xffff;
    w0 |= w2 & 0xffff0000;
    w4 = rhs[4];
    GTE_MFC2(9, c1x);
    GTE_MFC2(10, c1y);
    GTE_MFC2(11, c1z);
    GTE_MTC2_PAIR(0, w0, 1, w4);
    GTE_RTV0();

    dst[0] = c0x;
    dst[3] = c0y;
    dst[6] = c0z;
    dst[1] = c1x;
    dst[4] = c1y;
    dst[7] = c1z;

    GTE_MFC2(9, c2x);
    GTE_MFC2(10, c2y);
    GTE_MFC2(11, c2z);
    dst[2] = c2x;
    dst[5] = c2y;
    dst[8] = c2z;
}
