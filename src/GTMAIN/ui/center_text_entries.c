#include "gt_config.h"
#include "../race_labels.h"
#include "../gtmain_internal.h"

void center_text_entries(int font, struct RaceResultLabel *entries)
{
    int i;
    const char *text;
    int width;

    i = 0;
    while ((text = entries[i].text) != 0) {
        width = font_string_width(font, (char *)text);
        entries[i].width = width;
        entries[i].x = (320 - width) / 2;
        i++;
    }
}

#if GT_LOCALE_WEST
#include "gtmain_race_result_labels_west.inc"

void center_race_labels(void)
{
    center_text_entries(2, g_gtmain_track_banner_labels);
    center_text_entries(3, g_gtmain_race_caption_labels);
}
#endif
