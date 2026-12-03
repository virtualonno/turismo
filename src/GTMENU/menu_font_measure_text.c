#include <strings.h>
#include "gtmenu_internal.h"

extern short g_gtmenu_ascii_font_id;
int menu_font_line_height(int);
int measure_kerned_string(void *, char *);

int menu_font_measure_text(int unused_mode, char *text)
{
    char buf[2048];
    unsigned char *font = g_gtmenu_ascii_font_state;
    int total = 0;
    int mode = 0;
    int half;
    int k;

    half = menu_font_line_height(g_gtmenu_ascii_font_id) / 2;
    if (text == 0) {
        return 0;
    }
    for (k = 0; *text != 0; k++, text++) {
        unsigned char c = *text;
        if ((unsigned int)(c - 0x80) < 0x18) {
            if (mode == 0) {
                buf[k] = 0;
                total += measure_kerned_string(font, buf);
                mode = 1;
                k = 0;
            }
            buf[k++] = *text++;
            buf[k] = *text;
        } else {
            if (mode != 0) {
                buf[k] = 0;
                total += strlen(buf) * half;
                mode = 0;
                k = 0;
            }
            buf[k] = *text;
        }
    }
    buf[k] = 0;
    if (mode != 0) {
        total += strlen(buf) * half;
    } else {
        total += measure_kerned_string(font, buf);
    }
    return total;
}
