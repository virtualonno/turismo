/* Text: shortens a string until it is narrower than a width in font 1 and, if it was
   shortened, appends an ellipsis. */
#include "gt_crt.h"

int font_text_width_spaced(int face, char *text, int spacing);

#ifdef VERSION_US
extern const char ellipsis_text[];

void gtmain_string_truncate_ellipsis(char *str, int width)
{
    int len;
    int cut;

    cut = 0;
    len = crt_strlen(str);
    while (font_text_width_spaced(1, str, 0) >= width && --len >= 0) {
        str[len] = 0;
        cut = 1;
    }
    if (cut) {
        crt_strcat(str, (char *)ellipsis_text);
    }
}
const char ellipsis_text[4] = "...";
const char replay_sector_format[8] = "%d";
#elif defined(VERSION_EU)
void gtmain_string_truncate_ellipsis(char *str, int width)
{
    int len;
    int cut;

    cut = 0;
    len = crt_strlen(str);
    while (font_text_width_spaced(1, str, 0) >= width && --len >= 0) {
        str[len] = 0;
        cut = 1;
    }
    if (cut) {
        crt_strcat(str, "...");
    }
}
#endif
