#include "gtmain_internal.h"
#include "total_time.h"
#include "lap_time_list.h"
#include "race_font.h"

struct RaceResultLabel;
extern struct RaceResultLabel g_gtmain_track_banner_labels[];
int font_set_face();
int font_set_tint();
int font_print_string();

static void draw_race_label_by_index(int ot, int y, int color, int index)
{
    int offset;

    font_set_face(RACE_FONT_12);
    font_set_tint(color);
    offset = index << 3;
    font_print_string(ot, *(short *)((char *)g_gtmain_track_banner_labels + offset), y, *(int *)((char *)&g_gtmain_track_banner_text_base + offset));
}

extern struct RaceResultLabel g_gtmain_race_caption_labels[];

void draw_caption(int ot, int y, int color, int index)
{
    int offset;

    font_set_face(RACE_FONT_24);
    font_set_tint(color);
    offset = index << 3;
    font_print_string(ot, *(short *)((char *)g_gtmain_race_caption_labels + offset), y, *(int *)((int)&g_gtmain_race_caption_text_base + offset));
}

void draw_race_times(int ot)
{
#ifdef VERSION_EU
    draw_total_time(ot, 0x10, 0x28);
    draw_lap_time_list(ot, 0x10, 0x3e);
    draw_total_record(ot, 0xe0, 0x08);
    draw_fastest_lap(ot, 0xe0, 0x1e);
#else
    draw_total_time(ot, 0x10, 0x30);
    draw_lap_time_list(ot, 0x10, 0x46);
    draw_total_record(ot, 0xe0, 0x10);
    draw_fastest_lap(ot, 0xe0, 0x26);
#endif
}
