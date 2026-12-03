/* One record time row: a rule in the row colour, its label and the record entry's time. */
#include "race_font.h"
#include "box.h"
int menu_palette_color(int index, int level);
int menu_gray_color(int level);
int draw_spaced_text(int ot, int x, int y, int text, int spacing);
void draw_record_row(void *ot, int rank, int maximum, int x, int y, int intensity, char *name, int speed, int car, int flags, int fullHeight);
void font_set_face(int font);
void font_set_tint(unsigned int rgb);
void *draw_rect_outline(void *ot, const void *rect, unsigned int color);

typedef struct TimeEntry {
    char lead_padding[12];
    int time;
    unsigned short flags;
} TimeEntry;

void draw_record_time(int layer, int x, int y, int fade, TimeEntry *entry, const char *label, int colour)
{
    Box box;
    Box bounds;
    short top, right;
    int left, half;

    font_set_face(RACE_FONT_12);
    top = y - 2;
    right = x + 197;
    left = x - 122;
    bounds.edges.left = left;
    bounds.edges.top = top;
    bounds.edges.right = right;
    bounds.edges.bottom = top;
    box = bounds;
    draw_rect_outline(layer, &box, menu_palette_color(colour, fade) | 0x2000000);
    half = fade >> 1;
    font_set_tint(menu_gray_color(half));
    draw_spaced_text(layer, left, y - 18, label, 0);
    draw_record_row(layer, -1, 1, x - 130, y, half, entry, entry->time, entry->flags, 1, 1);
}
