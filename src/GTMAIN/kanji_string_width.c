int kanji_string_width(int str)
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

#endif
