#include "race_labels.h"
#include "gtmain_internal.h"

extern struct RaceResultLabel g_gtmain_track_banner_labels[10];
extern struct RaceResultLabel g_gtmain_race_caption_labels[22];

void center_race_labels(void)
{
    center_text_entries(2, g_gtmain_track_banner_labels);
    center_text_entries(3, g_gtmain_race_caption_labels);
}
