void matrix_scale(short *dst, int *src, int scale)
{
    unsigned int s;
    int r0, r1, r2;

    s = scale & 0xffff;
    GTE_LOAD_MAT5_NR4(src, 0, 1, 2, 3, 4);

    GTE_MTC2_PLAIN(0, s);
    GTE_MTC2_PLAIN(1, 0);
    GTE_RTV0();

    GTE_MTC2_PAIR(4, 0, 5, s);
    GTE_MTC2_PAIR(2, s << 16, 3, 0);

    GTE_MFC2(9, r0);
    GTE_MFC2(10, r1);
    GTE_MFC2(11, r2);
    GTE_CMD(0x48e012);
    dst[0] = r0;
    dst[3] = r1;
    dst[6] = r2;

    GTE_MFC2(9, r0);
    GTE_MFC2(10, r1);
    GTE_MFC2(11, r2);
    GTE_CMD(0x496012);
    dst[1] = r0;
    dst[4] = r1;
    dst[7] = r2;

    GTE_MFC2(9, r0);
    GTE_MFC2(10, r1);
    GTE_MFC2(11, r2);
    dst[2] = r0;
    dst[5] = r1;
    dst[8] = r2;
}
