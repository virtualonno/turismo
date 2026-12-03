#include "car_physics.h"
#include "gtmain_internal.h"

int ai_sample_lookahead(CarPhys *car, int ahead, int *dx_out, int *dy_out)
{
    int i = 0;
    int point[2];
    int *yp = point + 1;
    int line = car->line, partial_line = 4;
    int step = 0x10000;
    int hint = car->line_seg;
    /* kept: global-alloc priority puts ay/min in $a0/$a1 before dx/dy without pins */
    register int dx __asm__("$5");
    register int dy __asm__("$4");
    int ax;
    int ay, min;

    for (;;) {
        int pos = ahead + car->course_dist;
        if (line != partial_line) {
            course_line_sample(line, hint, pos, point, yp);
        } else {
            course_line_sample_open(line, hint, pos, point, yp);
        }
        dx = point[0];
        ax = car->pos[0];
        dx -= ax;
        dy = point[1];
        dy -= car->pos[1];
        ax = -dx;
        ay = -dy;
        if (ax < 0) {
            ax = dx;
        }
        min = ax;
        if (ay < 0) {
            ay = -ay;
        }
        if (ay < min) {
            min = ay;
        }
        ax += ay;
        ax -= min >> 1;
        ax = ax < 0x5000;
        if (ax) {
            if (i < 9) {
                ahead += step;
            }
            ++i;
            if (i < 10) {
                continue;
            }
        }
        break;
    }
    *dx_out = dx;
    *dy_out = dy;
    return ahead;
}
