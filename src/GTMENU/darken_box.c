#include "gtmenu_internal.h"

/* Darkens a box: a grey semi-transparent quad drawn in subtractive mode. */
void *draw_filled_rect(unsigned int *ot, unsigned int *rect, unsigned int color);
void *emit_tpage_prim(unsigned int *ot, unsigned short tpage);

int darken_box(int ot, int box, int level)
{
    level &= 0xff;
    draw_filled_rect(ot, box, level | level << 8 | level << 16 | 0x2000000);
    return emit_tpage_prim(ot, 0x40);
}

/* A darkened box whose shade pulses between calls. */

#if defined(VERSION_US)
extern char g_gtmenu_us_default_pulse_state[];
#define DEFAULT_PULSE_STATE g_gtmenu_us_default_pulse_state
#elif defined(VERSION_EU)
extern char g_gtmenu_eu_default_pulse_state[];
#define DEFAULT_PULSE_STATE g_gtmenu_eu_default_pulse_state
#else
extern char g_gtmenu_default_pulse_state[];
#define DEFAULT_PULSE_STATE g_gtmenu_default_pulse_state
#endif

void pulse_box(int ot, int box, struct PulseState *state)
{
    struct PulseState *p;
    unsigned char *level;
    short *direction;
    int sign;
    int delta;

    if (state == 0)
        state = (struct PulseState *)DEFAULT_PULSE_STATE;
    p = state;
    level = &p->level;
    direction = &p->direction;
    if (p->step == 0) {
        p->step = 3;
        p->direction = -1;
        p->level = 100;
    }
    sign = *direction;
    delta = sign * p->step;
    darken_box(ot, box, *level);
    *level = delta + *level;
    if (*level > 100) {
        *direction = -1;
        *level = 100;
    }
    if (*level < p->step) {
        *direction = 1;
        *level = 0;
    }
}
