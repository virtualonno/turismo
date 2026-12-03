int pack_gray_rgb(int gray)
{
    int ch;

    ch = gray & 0xff;
    return ch | ch << 8 | ch << 0x10;
}
