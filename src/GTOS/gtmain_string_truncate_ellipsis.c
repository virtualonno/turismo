/* Text: shortens a string until it is narrower than a width in font 1 and, if it was
   shortened, appends an ellipsis. */
#include "gt_config.h"
#include "gt_crt.h"

int font_text_width_spaced(int face, char *text, int spacing);

#if GT_LOCALE_WEST
#if GT_LOCALE_US
extern const char ellipsis_text[];
#define TRUNCATE_ELLIPSIS_STR ((char *)ellipsis_text)
#else
#define TRUNCATE_ELLIPSIS_STR "..."
#endif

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
        crt_strcat(str, TRUNCATE_ELLIPSIS_STR);
    }
}
#if GT_LOCALE_US
const char ellipsis_text[4] = "...";
const char replay_sector_format[8] = "%d";
#endif
#endif
