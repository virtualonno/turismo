/* Western race-result labels. The translated text lives in the language arena. */
#include "../race_labels.h"

#define LABEL(offset) { 0, 0, g_gtmain_eu_hud_locale_text_bank + (offset) }

static const char soclip_overflow[24] = "SOCLIPTMP(%d) >= 1024\n";

static const struct {
    char car[36];
    char course[36];
    char session[16];
} race_result_headings = {
    "CAR NAME  ----------------------",
    "COURSE NAME --------------------",
    "Xth Session ---"
};

char *g_gtmain_ordinal_suffix_table[] = {
    g_gtmain_str_ordinal_1st_base, g_gtmain_str_ordinal_1st_base + 4, g_gtmain_str_ordinal_1st_base + 8,
    g_gtmain_str_ordinal_1st_base + 12, g_gtmain_str_ordinal_1st_base + 16, g_gtmain_str_ordinal_1st_base + 20
};
struct RaceResultLabel g_gtmain_track_banner_labels[] = {
    LABEL(0x06b), LABEL(0x1fd), LABEL(0x291), LABEL(0x1cb), LABEL(0x2f2),
    LABEL(0x057), LABEL(0x0a3), LABEL(0x1f3), LABEL(0x0e4), { 0, 0, 0 }
};
struct RaceResultLabel g_gtmain_race_caption_labels[] = {
    LABEL(0x245), LABEL(0x09b), LABEL(0x1fd), LABEL(0x2a8), LABEL(0x1e4),
    { 0, 0, race_result_headings.session },
    { 0, 0, race_result_headings.course },
    LABEL(0x083), LABEL(0x2ba), LABEL(0x27e), LABEL(0x00b), LABEL(0x000),
    LABEL(0x183), LABEL(0x2e8),
    { 0, 0, race_result_headings.car },
    LABEL(0x205), LABEL(0x291), LABEL(0x08a), LABEL(0x1b4), LABEL(0x315),
    LABEL(0x306), { 0, 0, 0 }
};
signed char g_gtmain_replay_blink_counter = 0;
#undef LABEL
