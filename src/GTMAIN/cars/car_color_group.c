#include "../gtmain_internal.h"

static signed char k_gtmain_car_code_char_classes[52];

int car_color_group(int ch)
{
    int upper;
    int char_class;

    if ((unsigned char)(ch < 0x61) == 0) {
        upper = ch - 0x20;
    } else {
        upper = ch;
    }
    char_class = k_gtmain_car_code_char_classes[upper - '0'];
    return char_class;
}

/* Name generation groups digits and letters by character class. */
static signed char k_gtmain_car_code_char_classes[52] = {
    0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 9, 9, 9, 9, 9,
    9, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5,
    5, 5, 5, 5, 5, 6, 6, 6, 6, 6, 6, 9, 9, 9, 9, 9,
    0, 0, 0, 0,
};
