#include "gt_config.h"
int kanji_string_width(unsigned char *str)
{
    int width;

    width = 0;
    if (*str != 0) {
        do {
            str += 2;
            width += 0xc;
        } while (*str != 0);
    }
    return width;
}
#if GT_LOCALE_JP

#endif
