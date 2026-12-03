/* Time text: whether a time string is in the hours form ("H-MM'SS"t"). */
int time_has_hours(char *text)
{
    return (unsigned char)text[0] - '0' < 10U & text[1] == '-';
}

/* Time text: draws a time string one character at a time, digits and separators
   at their own advances. */
extern const char char_text[];
static char time_steps[12] = { 8, 8, 4, 8, 8, 4, 8, 8, 8, 0, 0, 0 };
static char time_steps_hours[12] = { 8, 8, 8, 8, 4, 8, 8, 4, 8, 8, 8, 0 };
static char time_offset_steps[12] = { 9, 8, 5, 9, 8, 5, 9, 9, 9, 0, 0, 0 };
static char time_offset_dy[12] = { 0, 0, 255, 0, 0, 255, 0, 0, 0, 0, 0, 0 };
static char time_offset_steps_hours[12] = { 9, 6, 9, 9, 3, 9, 8, 6, 9, 9, 9, 0 };
static char time_offset_dy_hours[12] = { 0, 255, 0, 0, 255, 0, 0, 255, 0, 0, 0, 0 };
int font_print_string(int ot, int x, int y, int str);

void draw_time(int ot, int x, int y, unsigned char *str)
{
    char *offsets = time_steps;
    char *buf = (char *)char_text;
    int i;

    if (time_has_hours(str)) {
        offsets = time_steps_hours;
    }
    for (i = 0; i < 9; i++) {
        char c = (*buf = *str++);
        if (c == 0) {
            break;
        }
        if (c == '1') {
            font_print_string(ot, x + 2, y, buf);
        } else {
            font_print_string(ot, x, y, buf);
        }
        x += offsets[i];
    }
}

static void draw_time_offset(int ot, int x, int y, unsigned char *str)
{
    char *x_offsets = time_offset_steps;
    char *y_offsets = time_offset_dy;
    char *buf = (char *)char_text;
    int i;

    if (time_has_hours(str)) {
        x_offsets = time_offset_steps_hours;
        y_offsets = time_offset_dy_hours;
    }

    for (i = 0; i < 9; i++) {
        if ((*buf = *str++) == 0) {
            break;
        }
        font_print_string(ot, x, y + y_offsets[i], buf);
        x += x_offsets[i];
    }
}
