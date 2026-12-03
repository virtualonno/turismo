#include <stdio.h>
#include "car_file_config.h"
#include "car_model_load.h"
#include "gt_crt.h"
#include "rotary_car.h"
#include "gtmenu_internal.h"

extern CarPreviewSlot g_gtmenu_car_preview_slots[16];
extern char g_gtmenu_car_model_mem_buf[];
int get_car_color_count_gtmenu(int car_index);
int load_car_slots(CarModelLoadEntry *slots, int count, void **bufs, void *tex_buf);

static void load_car_preview_slots(int car_index, int load_flags)
{
    unsigned char buf[0xc000];
    char *ptr;
    int i;
    int v;
    CarPreviewSlot *p;

    for (i = 0; i < 16; i++) {
        g_gtmenu_car_preview_slots[i].color_index = i;
        g_gtmenu_car_preview_slots[i].car_index = car_index;
    }
    ptr = g_gtmenu_car_model_mem_buf;
    v = get_car_color_count_gtmenu(car_index);
    p = g_gtmenu_car_preview_slots;
    load_car_slots((CarModelLoadEntry *)p, v, (void **)&ptr, buf);
    g_gtmenu_showroom_cam_zoom = 900;
    g_gtmenu_showroom_car_yaw = -100;
    g_gtmenu_car_preview_flags = 0x10000000;
}


static const unsigned short k_gtmenu_car_vram_tpages[2] = { 0x001e, 0x0000 };
static const unsigned short k_gtmenu_car_vram_cluts[16] = {
    0x782c, 0x792c, 0x7a2c, 0x7b2c, 0x7c2c, 0x7d2c, 0x7e2c, 0x7f2c,
    0x7830, 0x7930, 0x7a30, 0x7b30, 0x7c30, 0x7d30, 0x7e30, 0x7f30,
};
int loaded_car_index = -1;
extern char g_gtmenu_car_file_io_buf[];
int find_carcode_index(int code);
void car_file_set_base(int second_set);
int car_file_path(void);
void car_file_open(int buf, int size);

int load_car(struct MenuCarRequest *request, int option, int load_flags)
{
    char code[8];
    int ret;
    int idx;

    crt_strcpy(code, request->entry);
    if (option != 0) {
        code[4] = 'r';
    }
    printf("CARCODE=%s\n", code);
    idx = find_carcode_index((int)code);
    if (idx != loaded_car_index) {
        loaded_car_index = idx;
        configure_car_file((char *)car_file_path(), k_gtmenu_car_vram_tpages, k_gtmenu_car_vram_cluts, 1, 0x10);
        car_file_open((int)g_gtmenu_car_file_io_buf, 0x4000);
        car_file_set_base(0);
        load_car_preview_slots(loaded_car_index, load_flags);
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}

static void load_car_preview_env_tim(int tim_name)
{
    menu_img_load_tim(tim_name, 0x1e50280, -1, 0x10003c0, 0x800020, 1);
}

short g_gtmenu_showroom_color_idx = 0;
short g_gtmenu_showroom_car_yaw = 0;
short g_gtmenu_showroom_cam_pitch = -96;
short g_gtmenu_showroom_cam_zoom = 0;


void car_preview_rotate_yaw(int yaw_delta)
{
    g_gtmenu_showroom_car_yaw += yaw_delta;
}

void car_preview_set_viewport(unsigned short *viewport)
{
    g_gtmenu_car_preview_viewport.x = viewport[0];
    g_gtmenu_car_preview_viewport.y = viewport[1];
    g_gtmenu_car_preview_viewport.w = viewport[2];
    g_gtmenu_car_preview_viewport.h = viewport[3];
}

int car_preview_get_color_gtmenu(int car_slot)
{
    return g_gtmenu_showroom_color_idx;
}

void car_preview_set_color_gtmenu(int car_slot, int color_idx)
{
    g_gtmenu_showroom_color_idx = color_idx;
}

int car_preview_color_count_gtmenu(int car_slot)
{
    return get_car_color_count_gtmenu(loaded_car_index);
}

void car_preview_reset_flags(void)
{
    g_gtmenu_car_preview_flags = 0x10000000;
}

void car_preview_disable_shadow_gtmenu(void)
{
    g_gtmenu_car_preview_flags = 0;
}

void car_preview_set_distance_gtmenu(int distance)
{
    g_gtmenu_showroom_cam_zoom = distance;
}

int car_preview_get_distance_gtmenu(void)
{
    return g_gtmenu_showroom_cam_zoom;
}

int car_preview_prev_color_gtmenu(void)
{
    int color_count;
    int v2;

    color_count = get_car_color_count_gtmenu(loaded_car_index);
    v2 = *(unsigned short *)&g_gtmenu_showroom_color_idx - 0x1;
    *(short *)&g_gtmenu_showroom_color_idx = v2;
    if (v2 << 0x10 < 0) {
        *(short *)&g_gtmenu_showroom_color_idx = color_count;
    }
    return color_count;
}

void car_preview_next_color_gtmenu(int car_slot)
{
    int color_count;
    int v2;

    color_count = get_car_color_count_gtmenu(loaded_car_index);
    v2 = *(unsigned short *)&g_gtmenu_showroom_color_idx + 1;
    *(short *)&g_gtmenu_showroom_color_idx = v2;
    if ((unsigned char)(v2 << 0x10 >> 0x10 < color_count) == 0) {
        *(short *)&g_gtmenu_showroom_color_idx = 0;
    }
}

int car_preview_open_gtmenu(struct MenuCarRequest *request, struct CarPreviewViewportRect r, int racing_mod, int load_flags)
{
    int ret;

    if (r.x & 1) {
        r.x++;
    }
    g_gtmenu_car_preview_viewport = r;
    ret = load_car(request, racing_mod, load_flags);
    g_gtmenu_showroom_render_active = 1;
    return ret;
}

void car_preview_set_pitch_gtmenu(int pitch)
{
    g_gtmenu_showroom_cam_pitch = pitch;
}
