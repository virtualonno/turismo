unsigned int *FONT_EMIT_TPAGE_FN(unsigned short *font, unsigned int *ot)
{
    unsigned int gpu_stat = *(volatile unsigned int *)GPU_STATUS_ADDR;
    unsigned int cmd = (font[5] | (gpu_stat & 0x600)) | 0xe1000000;
    unsigned int *p = g_gpu_pkt_ptr;
    p[0] = 0x01000000;
    p[1] = cmd;
    __asm__ volatile(
        "lwl %0, 2(%1)\n\t"
        "swl %2, 2(%1)\n\t"
        "swl %0, 2(%3)"
        : "=&r"(cmd) : "r"(ot), "r"((unsigned int)((unsigned long)p << 8)), "r"(p) : "memory");
    g_gpu_pkt_ptr = p + 2;
    return p;
}
