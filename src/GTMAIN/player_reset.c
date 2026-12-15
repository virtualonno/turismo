#include "gt_crt.h"
#include "car_physics.h"

extern short gt_sin_tbl[];
extern char g_gtmain_player_car_records[];
extern unsigned char g_gtmain_car_specs[];
extern unsigned char g_gtmain_p1_entry_grid_slot;
void car_model_half_extents(char *model, char *out);
void place_car_on_grid(CarSlot *car, int grid_slot, int course);
int grid_course_sector(void);
void init_race_cars(void);
extern char g_gtmain_car_slots[];
struct CarPose { int x; int y; int z; unsigned char pad_0c[2]; unsigned short yaw; };
extern struct CarPose g_gtmain_car0_pose;
extern char *g_gtmain_car0_model_ptr;
void reset_player_car(void)
{
    CarSlot *slot = (CarSlot *)g_gtmain_car_slots;
    unsigned char a, b, c;

    /* base+0xC0 addressing shares g_gtmain_player_car_records base relocation */
    car_model_half_extents(g_gtmain_car0_model_ptr, g_gtmain_player_car_records + 0xC0);
    place_car_on_grid(slot, g_gtmain_p1_entry_grid_slot, grid_course_sector());
    a = g_gtmain_player_car_records[0x5C];
    b = g_gtmain_player_car_records[0x5D];
    c = g_gtmain_player_car_records[0x5E];
    crt_memset(&slot->phys, 0, sizeof(slot->phys));
    car_init(&slot->phys, g_gtmain_car_specs, slot->track_pos,
                  g_gtmain_car0_pose.x >> 4, g_gtmain_car0_pose.z >> 4,
                  gt_sin_tbl[g_gtmain_car0_pose.yaw & 0xfff], gt_sin_tbl[(g_gtmain_car0_pose.yaw & 0xfff) + 0x400],
                  a, b, 0, c);
    init_race_cars();
}

void set_player_transmission(int trans_mode);

void apply_player_transmission(int transmission_mode)
{
    set_player_transmission((unsigned char)(transmission_mode != 0));
}
