#include "gt_config.h"
#include "gt_race_manifests.h"
#include "../race_setup.h"
#include <sys/types.h>
#include <stdio.h>
#include "race/game_mode.h"
#include "gt_crt.h"
#include "../race_entry.h"
#include "../gtmain_internal.h"
#include "car/car_record.h"
#include "car/car_decls.h"
#include "../gtmain_data_externs.h"


struct RaceSettings {
    unsigned char unused0;
    unsigned char mode;
    unsigned char mode_to_option[RACE_PARAMS_MODE_TO_OPTION_SIZE];
    unsigned char option;
    unsigned char choice;
    unsigned char pad_0[6];
    unsigned char value;
};

void load_race_params(void)
{
    int index;
    struct RaceSettings *settings;
    int option;

    crt_memcpy(g_gtmain_catchup_boost_cfg, g_gtmain_event_setup_backup, 69);
    crt_memcpy(&g_gtmain_race_setup_block.event, &g_gtmain_default_race_params, sizeof(struct RaceParameters));
    index = current_race_param_index();
    if (index >= 0) {
#if GT_LOCALE_WEST
        crt_memcpy(&g_gtmain_race_setup_block.event, &g_gtmain_event_race_params_tbl[index], sizeof(struct RaceParameters));
#else
        struct RaceParameters *parameters = &g_gtmain_event_race_params_tbl[index];
        crt_memcpy(&g_gtmain_race_setup_block.event, parameters, sizeof(*parameters));
        printf("Race Paramater Number = %d %08X\n", index, parameters);
        hex_dump(&g_gtmain_race_setup_block.event, sizeof(*parameters));
#endif
        settings = (struct RaceSettings *)g_gtmain_session_settings;
    } else {
        settings = (struct RaceSettings *)g_gtmain_session_settings;
    }
    if ((unsigned char)g_gtmain_session_settings[1] == 2) {
        unsigned char configOption = settings->option;
        int configValue = settings->value;
        g_gtmain_race_setup_block.race_assist_option = configOption;
        set_tire_temperature_level(configValue);
        set_catchup_boost_level(settings->choice);
    }
    option = *(unsigned char *)&g_gtmain_driving_option_flag + 1;
    if (option >= 2) {
        option = 0;
    }
    g_gtmain_race_setup_block.controls[0].body_yaw_mode = option;
    g_gtmain_race_setup_block.controls[1].body_yaw_mode = option;
}

void shift_opponent_grid_slots(int player_slot)
{
    struct RaceEntryRecord *base = (struct RaceEntryRecord *)g_gtmain_race_entries;
    int i;
    for (i = 1; i < 6; i++) {
        if (base[i].grid_slot >= player_slot) {
            base[i].grid_slot++;
        }
    }
}

void setup_player_race_entry(int player_idx)
{
    unsigned short car_id = ((struct CarParts *)g_gtmain_player_car_records)[player_idx].setup.car_id;
    struct RaceEntry *dst = &g_gtmain_race_entries[player_idx];
    int id = g_gtmain_player_car_ids[player_idx];
    int b = g_gtmain_player_car_slot_meta[player_idx * 3];
    dst->id = id;
    dst->color = car_id >> 12;
    dst->grid_slot = b;
}


void setup_ghost_race_entry(void)
{
    int dst;
    unsigned int packed_car;
    unsigned short car_id;

    dst = (int)g_gtmain_p2_car_record;
    crt_memcpy(dst, (int)g_gtmain_replay_ghost_car_spec, 0x60);
    packed_car = *(unsigned short *)dst;
    car_id = *(unsigned short *)&g_gtmain_replay_ghost_car_flags;
    *(char *)&g_gtmain_entry1_grid_slot = 0;
    *(short *)&g_gtmain_entry1_car_id = car_id;
    *(char *)&g_gtmain_entry1_car_color = (char)((unsigned int)packed_car >> 0xc);
}

void setup_opponent_race_entries(void)
{
    unsigned long records = (unsigned long)g_gtmain_race_entries;
    int i;
    for (i = 1; i < 6; i++) {
        struct RaceEntry *dst = (struct RaceEntry *)(i * sizeof(struct RaceEntry) + records);
        dst->id = g_gtmain_ai_car_packed_base[i] & 0x1ff;
        dst->color = g_gtmain_ai_car_packed_base[i] >> 9;
        dst->grid_slot = i - 1;
    }
}


void setup_car_entries(void)
{
    crt_memset((int)g_gtmain_race_entries, 0, 0x1c8);
    setup_opponent_race_entries();
    switch (g_gtmain_active_event_kind) {
    case GAME_MODE_2P_BATTLE:
        setup_player_race_entry(0);
        setup_player_race_entry(1);
        break;
    case GAME_MODE_TIME_TRIAL:
        setup_player_race_entry(0);
        setup_ghost_race_entry();
        break;
    default:
        shift_opponent_grid_slots(g_gtmain_player_car_slot_meta[0]);
        setup_player_race_entry(0);
        break;
    }
    set_car_loader(get_car_file(), k_gtmain_car_vram_tex_slots, k_gtmain_car_vram_clut_coords, 6, 0xe);
}

/* How far a car's body reaches ahead of its position. */

int car_model_front_overhang(struct CarSlotData *data)
{
    struct CarSize *size = data->size;
    int shift = size->shift - 12;
    int len = size->front;
    if (shift >= 0) {
        len <<= shift;
    } else {
        len >>= -shift;
    }
    return len;
}
