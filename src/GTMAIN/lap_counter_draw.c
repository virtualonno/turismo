#include "gt_crt.h"
#include "race_font.h"

struct LapCounterCarSlot {
    unsigned char pad[0x60];
    short lap;
};
extern short g_gtmain_race_lap_limit;
#if defined(VERSION_US) || defined(VERSION_EU)
extern char k_gtmain_hud_lap_label[];
#else
const char k_gtmain_hud_lap_label[4] = "LAP";
#endif
void font_set_tint(int);
void font_set_face(int);
void font_printf(int ot, int x, int y, char *fmt, ...);
int font_print_string(int ot, int x, int y, int text);

void draw_lap_counter(void *ot, int x, int y, struct LapCounterCarSlot *car)
{
    char buf[32];
    int lap = car->lap;
    int total;
    if (lap <= 0) {
        lap = 1;
    }
    total = (g_gtmain_race_lap_limit > 0) ? g_gtmain_race_lap_limit : lap;
    if (lap > total) {
        lap = total;
    }
    if (lap >= 100) {
        lap = 99;
    }
    if (total >= 100) {
        total = 99;
    }
    font_set_tint(16512);
    font_set_face(RACE_FONT_8);
#if defined(VERSION_US) || defined(VERSION_EU)
    font_print_string(ot, x, y, k_gtmain_hud_lap_label);
#else
    font_printf(ot, x, y, k_gtmain_hud_lap_label);
#endif
    crt_sprintf_gtos_alias(buf, "%d/%d", lap, total);
    font_set_face(RACE_FONT_12);
    font_print_string(ot, x, y + 9, buf);
}
