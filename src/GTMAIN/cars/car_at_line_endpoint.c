/* Whether a car driving its line (state 2) is at that line's first or last segment. */
#include "../car_physics.h"
#include "../course_line.h"

enum {
    LINE_END_CAR_STATE_AI = 2
};

int car_at_line_endpoint(CarPhys *car)
{
    int count;
    if (car->state != LINE_END_CAR_STATE_AI) return 0;
    if (car->line == 3) return 0;
    if (car->line == 4) return 0;
    if (car->ai_recovery_state != CAR_AI_RECOVERY_NONE) return 0;
    count = g_gtmain_course_line_tbl_ptr->lines[car->line]->count;
    if (car->line_seg == 0) return 1;
    if (car->line_seg == count - 1) return 1;
    return 0;
}
