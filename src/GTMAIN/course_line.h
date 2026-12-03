/* The course's racing lines, indexed by a car's line number: line 3 is driven into and out of
 * the pits, line 4 holds the pit stops. */
#ifndef COURSE_LINE_H
#define COURSE_LINE_H

enum {
    COURSE_LINE_SEG_STRAIGHT = 0,
    COURSE_LINE_SEG_CORNER = 1
};

typedef struct {
    int f00;
    int x;
    int y;
    int f0c;
    int f10;
    int pos;
    int radius;
    int f1c;
    int bank_angle;
    int angle;
} CourseLineWaypoint;

typedef struct {
    int count; /* segments along the line */
    CourseLineWaypoint segs[1];
} CourseLine;

typedef CourseLine LineHdr;

typedef struct {
    int flag; /* > 0 while lines[] hold offsets from the table; negated once they are pointers */
    int f04;
    CourseLine *lines[8]; /* null where the course has no such line */
} CourseLineTbl;

extern CourseLineTbl *g_gtmain_course_line_tbl_ptr;

int course_line_pick(unsigned int pref);
int course_line_toward_1(int line);
int course_line_toward_2(unsigned int line);
int course_line_rejoin(int line);
int course_line_pit_in(int line);
int course_line_pit_stop(int line);
void car_set_line(int car_addr, int line);

#endif
