#include "screen_rect.h"
#include "gt_crt.h"
#include "gtmenu_internal.h"

/* The selected row's highlight: a shaded bar whose level pulses between 0 and 128. */

static int bar_pulse_step = 1;
static int bar_pulse_level = 0x7f;
void *draw_filled_rect(unsigned int *ot, unsigned int *rect, unsigned int color);

void draw_selection_bar(int ot, int x, int y, int w, int slow)
{
    short h = 30;
    short step;
    short x2, y2;
    ScreenRect rect;

    if (x >= 641 || (unsigned int)y >= 481) {
        return;
    }
    if (slow != 0) {
        step = (short)(bar_pulse_step * 2.5);
    } else {
        step = bar_pulse_step * 5;
    }
    x2 = x + w - 1;
    y2 = h + y - 1;
    {
        ScreenRect bounds;
        bounds.x0 = x;
        bounds.y0 = y;
        bounds.x1 = x2;
        bounds.y1 = y2;
        rect = bounds;
    }
    draw_filled_rect(ot, &rect, *(unsigned char *)&bar_pulse_level);
    bar_pulse_level += step;
    if (bar_pulse_level >= 129) {
        bar_pulse_step = -1;
        bar_pulse_level = 128;
    }
    if (bar_pulse_level < 0) {
        bar_pulse_step = 1;
        bar_pulse_level = 0;
    }
}

/* The back page: the page a "BP" href names, for the pad handler to load. */

static char back_page_set;
extern char g_gtmenu_back_page_name[];

void set_back_page(char *href)
{
    crt_strcpy(g_gtmenu_back_page_name, href + 3);
    back_page_set = 1;
}

char *get_back_page(void)
{
    if (back_page_set != 0) {
        return g_gtmenu_back_page_name;
    }
    return 0;
}

static char back_page_set = 0;

void clear_back_page(void)
{
    back_page_set = 0;
}
