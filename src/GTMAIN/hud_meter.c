#include "race_font.h"
#include "gtmain_internal.h"

struct GraphSection {
    short labelX, labelY;
    unsigned int tick_inner_xy, band_inner_xy, band_outer_xy;
};

struct Graph {
    char pad[6];
    short count;
    short split;
    short reserved;
    struct GraphSection sections[1];
};

struct GraphState {
    char pad[2344];
    struct Graph graph;
};

struct GraphLine {
    unsigned int tag, color;
    unsigned int xy[2];
};

struct GraphQuad {
    unsigned int tag, color;
    unsigned int xy[4];
};

void font_printf(int, int, int, char *, ...);
void font_set_face(int font);
void font_set_tint(unsigned int rgb);

#define LINK(ot, p) { \
    unsigned int link, sh = (unsigned int)(p) << 8; \
    __asm__ volatile ("lwl %0, 2(%1)" : "=r"(link) : "r"(ot) : "memory"); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(sh), "r"(ot) : "memory"); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(link), "r"(p) : "memory"); \
}

void draw_tachometer_dial(unsigned int *ot, int x, int y, struct GraphState *state)
{
    struct Graph *graph = &state->graph;
    unsigned int origin = (y << 16) | x;
    int i = 0;
    int count = graph->count;
    struct GraphLine *line = (struct GraphLine *)g_gpu_pkt_ptr;
    struct GraphQuad *quad;
    int split;

    for (; i < count; i++, line++) {
        line->tag = 0x03000000;
        if ((i & 3) == 0)
            line->color = 0x40ffffff;
        else
            line->color = 0x40c0c0c0;
        line->xy[0] = origin + graph->sections[i].tick_inner_xy;
        line->xy[1] = origin + graph->sections[i].band_inner_xy;
        LINK(ot, line);
    }
    quad = (struct GraphQuad *)line;
    split = graph->split;
    for (i = 0; i < count - 1; i++, quad++) {
        quad->tag = 0x05000000;
        if (i < split)
            quad->color = 0x28000000;
        else
            quad->color = 0x28000080;
        quad->xy[0] = origin + graph->sections[i].band_inner_xy;
        quad->xy[1] = origin + graph->sections[i].band_outer_xy;
        quad->xy[2] = origin + graph->sections[i + 1].band_inner_xy;
        quad->xy[3] = origin + graph->sections[i + 1].band_outer_xy;
        LINK(ot, quad);
    }
    g_gpu_pkt_ptr = (unsigned int *)quad;
    font_set_face(RACE_FONT_6);
    font_set_tint(0x808080);
    count = graph->count;
    for (i = 0; i < count; i += 4) {
        int labelX = x + graph->sections[i].labelX;
        if (i < 40)
            labelX -= 3;
        else
            labelX -= 7;
        font_printf((int)ot, labelX, y + graph->sections[i].labelY - 3, "%d", i / 4);
    }
}
#undef LINK

void font_draw_mono_string(int ot, int x, int y, char *s);
void *draw_rect_poly(unsigned int *ot, unsigned int *rect, unsigned int color);

void draw_gear(int ctx, int x, int y, int box, unsigned char *car)
{
    char text[2];
    int gear;
    int flag;
    int color;

    gear = car[0x48];
    flag = car[0x6c3];
    if (gear != 0) {
        text[0] = gear + '0';
    } else {
        text[0] = 'R';
    }
    text[1] = '\0';
    color = 0x4080;
    if (flag != 1) {
        color = 0x2040;
    }
    font_set_face(RACE_FONT_12);
    font_set_tint(color);
    font_draw_mono_string(ctx, x, y, text);
    draw_rect_poly(ctx, box, 0);
}

typedef struct {
    char before_speed_padding[76];
    short speed;
    short rpm;
    char before_max_rpm_padding[2268];
    short max_rpm_round;
} DisplayInput;

typedef struct {
    unsigned int rgb;
    short xy[2];
} NeedleVertex;

typedef struct {
    unsigned int tag;
    NeedleVertex vertices[4];
} NeedleQuad;

#if defined(VERSION_US)
extern unsigned char g_gtmain_us_speed_unit_flag;
#define speedUnit g_gtmain_us_speed_unit_flag
#elif defined(VERSION_EU)
extern unsigned char g_gtmain_eu_speed_unit_flag;
#define speedUnit g_gtmain_eu_speed_unit_flag
#endif

int rotate_meter_point(short *point, int angle, int x0, int y0);
struct GraphState;
int font_print_string(int ot, int x, int y, int text);

void draw_meter(int ctx, int x, int y, char *car)
{
    unsigned int *ot = (unsigned int *)ctx;
    DisplayInput *input = (DisplayInput *)car;
    NeedleQuad *quad;
    short angle;
    int speed;
    unsigned int link;
    short box[4];
    int top;

    angle = input->rpm * 2298 / input->max_rpm_round + 1399;
    quad = (NeedleQuad *)g_gpu_pkt_ptr;
    quad->tag = 0x08000000;
    quad->vertices[0].rgb = 0x388080ff;
    quad->vertices[0].xy[0] = 601;
    quad->vertices[0].xy[1] = 9;
    quad->vertices[1].rgb = 0x80;
    quad->vertices[1].xy[0] = 601;
    quad->vertices[1].xy[1] = -9;
    quad->vertices[2].rgb = 0x8080ff;
    quad->vertices[2].xy[0] = -156;
    quad->vertices[2].xy[1] = 24;
    quad->vertices[3].rgb = 0x80;
    quad->vertices[3].xy[0] = -156;
    quad->vertices[3].xy[1] = -24;
    rotate_meter_point(quad->vertices[0].xy, angle, x, y);
    rotate_meter_point(quad->vertices[1].xy, angle, x, y);
    rotate_meter_point(quad->vertices[2].xy, angle, x, y);
    rotate_meter_point(quad->vertices[3].xy, angle, x, y);
    {
        unsigned int *q = (unsigned int *)quad;
        unsigned int addr = (unsigned int)q << 8;
        __asm__ ("lwl %0, 2(%1)" : "=r"(link) : "r"(ot), "m"(*ot));
        __asm__ ("swl %1, 2(%2)" : "=m"(*ot) : "r"(addr), "r"(ot));
        __asm__ ("swl %1, 2(%2)" : "=m"(*q) : "r"(link), "r"(q));
    }
    quad++;
    g_gpu_pkt_ptr = (unsigned int *)quad;
    draw_tachometer_dial(ot, x, y, (struct GraphState *)car);
    speed = input->speed;
    if (speed < 0)
        speed = -speed;
    font_set_tint(0x4080);
    font_set_face(RACE_FONT_12);
    font_printf(ctx, x + 26, y + 48, "%3d", speed);
    font_set_face(RACE_FONT_8);
#if defined(VERSION_US) || defined(VERSION_EU)
    font_print_string(ctx, x + 42, y + 66, (int)(!speedUnit ? "km/h" : "mph"));
#else
    font_print_string(ctx, x + 42, y + 66, (int)"km/h");
#endif
    top = y + 28;
    box[0] = x + 47;
    box[2] = x + 63;
    box[1] = top;
    box[3] = y + 44;
    draw_gear(ctx, x + 50, top, (int)box, (unsigned char *)car);
}
