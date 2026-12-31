#include "../course_line.h"

enum {
    COURSE_LINE_CENTER = 0,
    COURSE_LINE_LEFT = 1,
    COURSE_LINE_RIGHT = 2,
    COURSE_LINE_PIT_LANE = 3,
    COURSE_LINE_PIT_STOP = 4,
    COURSE_LINE_ALT = 5,
    COURSE_LINE_MAIN = 6
};

/* The next line over toward line 1 (2 to 0, 0 or 6 to 1), or -1 when there is none. */

int course_line_toward_1(int line)
{
    switch (line) {
    case COURSE_LINE_RIGHT:
        if (g_gtmain_course_line_tbl_ptr->lines[0] != 0) {
            return 0;
        }
        /* fallthrough */
    case COURSE_LINE_CENTER:
    case COURSE_LINE_MAIN:
        if (g_gtmain_course_line_tbl_ptr->lines[1] != 0) {
            return 1;
        }
        /* fallthrough */
    case COURSE_LINE_LEFT:
    case COURSE_LINE_PIT_LANE:
    case COURSE_LINE_PIT_STOP:
    case COURSE_LINE_ALT:
    default:
        return -1;
    }
}

/* The next line over toward line 2 (1 to 0, 0 or 6 to 2), or -1 when there is none. */

int course_line_toward_2(unsigned int line)
{
    int next;

    switch (line) {
    case COURSE_LINE_LEFT:
        if (g_gtmain_course_line_tbl_ptr->lines[0] != 0) {
            next = 0;
            break;
        }
        /* fallthrough */
    case COURSE_LINE_CENTER: case COURSE_LINE_MAIN:
        if (g_gtmain_course_line_tbl_ptr->lines[2] != 0) {
            next = 2;
            break;
        }
        /* fallthrough */
    case COURSE_LINE_RIGHT:
    case COURSE_LINE_PIT_LANE:
    case COURSE_LINE_PIT_STOP:
    case COURSE_LINE_ALT:
    default:
        next = -1;
        break;
    }
    return next;
}

/* The line to rejoin from another: line 6's pick, or -1 when already on line 6. */

int course_line_rejoin(int line)
{
    int next;

    if (line != 6) {
        next = course_line_pick(6);
    } else {
        next = -1;
    }
    return next;
}

/* Line 3 when the course has it and the car is not already on it, else -1. */

int course_line_pit_in(int line)
{
    if (g_gtmain_course_line_tbl_ptr->lines[3] == 0) {
        return -1;
    }
    if (line == 3) {
        return -1;
    }
    return 3;
}

/* The pit lane (line 4) when the course has it and the car is not already on it, else -1. */

int course_line_pit_stop(int line)
{
    if (g_gtmain_course_line_tbl_ptr->lines[4] == 0) {
        return -1;
    }
    if (line == 4) {
        return -1;
    }
    return 4;
}
