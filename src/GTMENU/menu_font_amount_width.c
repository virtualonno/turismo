#include <strings.h>
#include "gtmenu_internal.h"


enum {
    MF_AMT_FONT_16 = 0,
    MF_AMT_FONT_24 = 1,
    MF_AMT_FONT_18_A = 2,
    MF_AMT_FONT_18_B = 3
};

int menu_font_amount_width(int font_id, char *str)
{
    int w;
    int cw;
    int len;
    int i;

    if (str == 0) {
        return 0;
    }
    switch (font_id) {
    case MF_AMT_FONT_16:
        cw = 14;
        break;
    case MF_AMT_FONT_24:
        cw = 24;
        break;
    case MF_AMT_FONT_18_A:
    case MF_AMT_FONT_18_B:
        cw = 18;
        break;
    default:
        return 0;
    }
    w = 0;
    len = strlen(str);
    for (i = 0; i < len; i++) {
        if (str[i] == ',') {
            w += 4;
        } else {
            w += cw;
        }
    }
    return w;
}
