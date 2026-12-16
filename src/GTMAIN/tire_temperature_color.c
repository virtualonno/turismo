#include "car_physics.h"
#include "tire_temperature_color.h"

int tire_temperature_color(int temperature)
{
    int scaled;
    int color;

    scaled = temperature << 2;
    if ((unsigned char)(scaled < -255) != 0) {
        color = 0;
    } else {
        if (scaled < 0) {
            color = (scaled + 0xff & 0xff) << 8 | (0 - scaled & 0xff) << 0x10;
        } else if ((unsigned char)(scaled < 0x100) == 0) {
            color = (((scaled & 0xfc) ^ 0xff) << 8) | 0xff;
        } else {
            color = (scaled & 0xff) | 0xff00;
        }
    }
    return color;
}

/* Race display: one tyre's temperature bar, filled in the colour of its temperature. */
void *draw_rect_poly(void *ot, const void *rect, unsigned int color);

static void draw_tire_temperature_bar(int ot, int x, int y, int temperature_index)
{
    int color;
    short rect[4];

    rect[0] = x;
    rect[1] = y;
    rect[2] = x + 2;
    rect[3] = y + 6;
    color = tire_temperature_color(temperature_index);
    draw_rect_poly(ot, rect, color);
}

void *add_tpage_prim(void *ot, unsigned short tpage);
void *add_sprite_prim(void *ot, unsigned int xy0, unsigned int uv0, unsigned int wh, unsigned int rgb0);

void draw_wheel_icon(unsigned int *ot, int x, int y, CarSlot *car)
{
    draw_tire_temperature_bar(ot, x + 1, y + 2, car->phys.w[0].temperature_index);
    draw_tire_temperature_bar(ot, x + 12, y + 2, car->phys.w[1].temperature_index);
    draw_tire_temperature_bar(ot, x + 1, y + 17, car->phys.w[2].temperature_index);
    draw_tire_temperature_bar(ot, x + 12, y + 17, car->phys.w[3].temperature_index);
    add_sprite_prim(ot, (x & 0xffff) | (y << 16), 0x1f1a6280, 0x1a0010, 0);
    add_tpage_prim(ot, 0x206);
}
