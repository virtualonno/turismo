int kanji_string_width_gtmain(int str)
{
    int width;

    width = 0;
    if (*(unsigned char *)str != 0) {
        do {
            str += 2;
            width += 0xc;
        } while (*(unsigned char *)str != 0);
    }
    return width;
}
#if !defined(VERSION_US) && !defined(VERSION_EU)
asm("\t.globl\tkanji_string_width\nkanji_string_width = kanji_string_width_gtmain\n");
#endif
