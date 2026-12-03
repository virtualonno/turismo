#include "race_timing.h"
#include "gtmain_internal.h"
#include "race_labels.h"
#include "race_font.h"

extern struct RaceResultLabel g_gtmain_track_banner_labels[];
void font_set_face(int font);
void font_set_tint(unsigned int rgb);
int font_print_string(int ot, int x, int y, int text);

typedef struct BannerRenderCtx {
    unsigned char pad[0x7d4];
    unsigned char type;
} RenderContext;

#if defined(VERSION_US) || defined(VERSION_EU)
extern short g_gtmain_finish_phase;
#endif

enum {
    STATUS_BANNER_PHASE_RUNNING = 0
};

enum {
    STATUS_BANNER_WRONG_WAY = 1,
    STATUS_BANNER_CAUTION = 4,
    STATUS_BANNER_PIT_IN = 5,
    STATUS_BANNER_PIT_OUT = 6,
    STATUS_BANNER_FINAL_LAP = 11
};

void draw_race_status_banner(int ot, int y, RenderContext *context)
{
    int index;
    int color;
    int offset;

#if defined(VERSION_US) || defined(VERSION_EU)
    if (g_gtmain_finish_phase != STATUS_BANNER_PHASE_RUNNING)
        return;
#endif
    color = 0x808080;
    index = -1;
    switch (context->type) {
    case STATUS_BANNER_WRONG_WAY:
        color = 0x80;
        index = 4;
        break;
    case STATUS_BANNER_FINAL_LAP:
        color = 0x808080;
        index = 5;
        break;
    case STATUS_BANNER_CAUTION:
        color = 0x8080;
        index = 6;
        break;
    case STATUS_BANNER_PIT_IN:
        color = 0x8000;
        index = 7;
        break;
    case STATUS_BANNER_PIT_OUT:
        color = 0x8000;
        index = 8;
        break;
    }
    if (index >= 0) {
        font_set_face(RACE_FONT_12);
        font_set_tint(color);
        offset = index * 8;
        font_print_string(ot, *(short *)((char *)g_gtmain_track_banner_labels + offset), y,
                     *(int *)((char *)&g_gtmain_track_banner_text_base + offset));
#if defined(VERSION_US) || defined(VERSION_EU)
        hide_lap_checkpoint_time();
#endif
    }
}
