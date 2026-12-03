/* Menu preview of a car model from the current car table. */
#include "car_preview.h"
#include "race_entry.h"

struct RaceEntryRecord {
    int f0;
    unsigned short f4;
    unsigned short f6;
    int f8;
    char pad[64];
};
void car_display_render(int ot, int cx, int cy, int yaw, void *model, int tpage, unsigned short clut, int env_tpage, unsigned short env_clut, int dist, int flags);

void draw_car_preview(int ot, int x, int y, int yaw, int projection, int car, int flags, int palette)
{
    struct RaceEntryRecord *tbl = (struct RaceEntryRecord *)g_gtmain_race_entries;
    struct RaceEntryRecord *e = &tbl[car];
    car_display_render(ot, x, y, yaw, (void *)e->f8, e->f6, e->f4 + (palette << 8), 6, 32723, projection, flags);
}
