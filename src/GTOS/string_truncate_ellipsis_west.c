#include "gt_config.h"
#if GT_LOCALE_WEST
int font_text_width_spaced(int font, char *str, int spacing);
int crt_strlen(const char *);
char *crt_strcat(char *dst, const char *src);

void string_truncate_ellipsis(char *str, int width)
{
    int len;
    int truncated;

    truncated = 0;
    len = crt_strlen(str);
    while (font_text_width_spaced(1, str, 0) >= width && --len >= 0) {
        str[len] = '\0';
        truncated = 1;
    }
    if (truncated) {
        crt_strcat(str, "...");
    }
}
#endif
