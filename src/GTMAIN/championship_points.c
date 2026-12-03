#include <stdio.h>
#include "car_physics.h"
#include "gt_crt.h"
#include "race_entry.h"
#include "gtmain_internal.h"

void setting_save_list_input_us(char *label)
{
    int i;
    printf("%s - point:", label);
    for (i = 0; i < 6; i++) {
        printf(" %d", g_gtmain_champ_points[i]);
    }
    printf("\n");
}

void print_championship_ranks(char *label)
{
    int i;
    printf("%s - point:", label);
    for (i = 0; i < 6; i++) {
        printf(" %d", g_gtmain_grid_order_map[i]);
    }
    printf("\n");
}

void clear_championship_points(void)
{
    int i;

    crt_memset(g_gtmain_champ_points, 0, 6 * sizeof(*g_gtmain_champ_points));
    for (i = 0; i < 6; i++) {
        g_gtmain_grid_order_map[i] = i;
    }
    setting_save_list_input_us("Clear");
}

extern short g_gtmain_total_entrant_slots;
extern unsigned short g_gtmain_champ_points[];
extern char g_gtmain_car_slots[];

void load_championship_points(void)
{
    int i;

    for (i = 0; i < g_gtmain_total_entrant_slots; i++) {
        ((CarSlot *)g_gtmain_car_slots)[i].champ_points = g_gtmain_champ_points[i];
    }
    setting_save_list_input_us("Load");
}

extern char g_gtmain_session_settings[];

void save_championship_points(void)
{
    int i;

    if ((*(int *)g_gtmain_session_settings & 0xffff00) == 0x10300) {
        for (i = 0; i < g_gtmain_total_entrant_slots; i++) {
            g_gtmain_champ_points[i] = ((CarSlot *)g_gtmain_car_slots)[i].champ_points;
        }
        setting_save_list_input_us("Save");
    }
}

void promote_player_rank_slot(void)
{
    int v = g_gtmain_grid_order_map[0];
    if (v != 0) {
        int i;
        g_gtmain_grid_order_map[0] = 0;
        for (i = 1; i < 6; i++) {
            if (g_gtmain_grid_order_map[i] < v) {
                g_gtmain_grid_order_map[i]++;
            }
        }
    }
}

struct ChampionshipCarSpecCopy {
    short data[193];
};
struct ChampionshipRaceEntryCopy {
    int data[19];
};
extern unsigned char g_gtmain_car_specs[];
extern short g_gtmain_ai_car_packed_ids[6];
extern unsigned char g_gtmain_grid_order_map[6];

void reorder_championship_grid(void)
{
    struct ChampionshipCarSpecCopy saved_car_specs[6];
    struct ChampionshipRaceEntryCopy saved_race_entries[6];
    short saved_champ_points[6];
    short saved_ai_car_ids[6];
    int i;
    print_championship_ranks("PrevRank");
    promote_player_rank_slot();
    print_championship_ranks("PostRank");
    crt_memcpy(saved_car_specs, g_gtmain_car_specs, sizeof(saved_car_specs));
    crt_memcpy(saved_race_entries, g_gtmain_race_entries, sizeof(saved_race_entries));
    crt_memcpy(saved_champ_points, g_gtmain_champ_points, sizeof(saved_champ_points));
    crt_memcpy(saved_ai_car_ids, g_gtmain_ai_car_packed_ids, sizeof(saved_ai_car_ids));
    setting_save_list_input_us("PrevAdj");
    for (i = 0; i < 6; i++) {
        int dst = g_gtmain_grid_order_map[i];
        ((struct ChampionshipCarSpecCopy *)g_gtmain_car_specs)[dst] = saved_car_specs[i];
        ((struct ChampionshipRaceEntryCopy *)g_gtmain_race_entries)[dst] = saved_race_entries[i];
        g_gtmain_champ_points[dst] = saved_champ_points[i];
        if (i != 0) {
            g_gtmain_ai_car_packed_ids[dst - 1] = saved_ai_car_ids[i - 1];
        }
    }
    setting_save_list_input_us("PostAdj");
}
