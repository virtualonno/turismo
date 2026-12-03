#include "gtmain_internal.h"

typedef struct { char pad[0x26]; unsigned short point; } LoadCar;
extern short g_gtmain_total_entrant_slots;
extern unsigned short g_gtmain_champ_points[];
extern char g_gtmain_car_slots[];

void load_championship_points(void)
{
    int i;

    for (i = 0; i < g_gtmain_total_entrant_slots; i++) {
        ((LoadCar *)(g_gtmain_car_slots + i * 3380))->point = g_gtmain_champ_points[i];
    }
    setting_save_list_input_us("Load");
}

typedef struct { char lead_padding[0x26]; unsigned short point; } RaceCarSlotRecord;
extern char g_gtmain_session_settings[];

void save_championship_points(void)
{
    int i;

    if ((*(int *)g_gtmain_session_settings & 0xffff00) == 0x10300) {
        for (i = 0; i < g_gtmain_total_entrant_slots; i++) {
            g_gtmain_champ_points[i] = ((RaceCarSlotRecord *)(g_gtmain_car_slots + i * 3380))->point;
        }
        setting_save_list_input_us("Save");
    }
}
