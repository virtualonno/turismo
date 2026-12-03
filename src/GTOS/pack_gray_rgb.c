int menu_gray_color(int gray)
{
    int ch;

    ch = gray & 0xff;
    return ch | ch << 8 | ch << 0x10;
}
