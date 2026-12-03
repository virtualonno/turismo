#include <sys/types.h>
#include <stdio.h>
#include "game_mode.h"
#include "gt_crt.h"
#include "race_entry.h"
#include "gtmain_internal.h"

extern char g_gtmain_default_race_params[];
extern char g_gtmain_event_race_params_tbl[];
extern char g_gtmain_catchup_boost_cfg[];
extern int g_gtmain_race_assist_option;
extern int g_gtmain_driving_option_flag;
extern char g_gtmain_session_settings[];

struct RaceParameters {
    unsigned char bytes[32];
};

struct RaceSettings {
    unsigned char unused0;
    unsigned char mode;
#if defined(VERSION_US) || defined(VERSION_EU)
    unsigned char unused2[1040];
#else
    unsigned char unused2[1036];
#endif
    unsigned char option;
    unsigned char choice;
    unsigned char after_choice_padding[6];
    unsigned char value;
};

void load_race_params(void)
{
    int index;
    struct RaceSettings *settings;
    char *options;
    int option;

    crt_memcpy(g_gtmain_catchup_boost_cfg, g_gtmain_event_setup_backup, 69);
    crt_memcpy(g_gtmain_ai_steer_gain_index + 17, g_gtmain_default_race_params, 32);
    index = current_race_param_index();
    if (index >= 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        crt_memcpy(g_gtmain_ai_steer_gain_index + 17, &((struct RaceParameters *)g_gtmain_event_race_params_tbl)[index], 32);
#else
        struct RaceParameters *parameters = &((struct RaceParameters *)g_gtmain_event_race_params_tbl)[index];
        crt_memcpy(g_gtmain_ai_steer_gain_index + 17, parameters, 32);
        printf("Race Paramater Number = %d %08X\n", index, parameters);
        hex_dump(g_gtmain_ai_steer_gain_index + 17, 32);
#endif
        settings = (struct RaceSettings *)g_gtmain_session_settings;
    } else {
        settings = (struct RaceSettings *)g_gtmain_session_settings;
    }
    if ((unsigned char)g_gtmain_session_settings[1] == 2) {
        unsigned char configOption = settings->option;
        int configValue = settings->value;
        *(unsigned char *)&g_gtmain_race_assist_option = configOption;
        set_tire_temperature_level(configValue);
        set_catchup_boost_level(settings->choice);
    }
    option = *(unsigned char *)&g_gtmain_driving_option_flag + 1;
    if (option >= 2) {
        option = 0;
        options = g_gtmain_ai_steer_gain_index;
    } else {
        options = g_gtmain_ai_steer_gain_index;
    }
    options[0] = option;
    options[11] = option;
}

void shift_opponent_grid_slots(int player_slot)
{
    struct RaceEntryRecord *base = (struct RaceEntryRecord *)g_gtmain_race_entries;
    int i;
    for (i = 1; i < 6; i++) {
        if (base[i].f3 >= player_slot) {
            base[i].f3++;
        }
    }
}

struct PlayerCarRecordView {
    unsigned short f0;
    unsigned char pad[94];
};
extern char g_gtmain_player_car_records[];
extern short g_gtmain_player_car_ids[];
extern signed char g_gtmain_player_car_slot_meta[];
void setup_player_race_entry(int player_idx)
{
    unsigned short f0 = ((struct PlayerCarRecordView *)g_gtmain_player_car_records)[player_idx].f0;
    struct RaceEntry *dst = &g_gtmain_race_entries[player_idx];
    int id = g_gtmain_player_car_ids[player_idx];
    int b = g_gtmain_player_car_slot_meta[player_idx * 3];
    dst->id = id;
    dst->color = f0 >> 12;
    dst->grid_slot = b;
}

extern int g_gtmain_entry1_car_id;
extern int g_gtmain_entry1_car_color;
extern int g_gtmain_entry1_grid_slot;
extern int g_gtmain_replay_ghost_car_flags;

void setup_ghost_race_entry(void)
{
    int dst;
    unsigned int v2;
    unsigned short v3;

    dst = (int)g_gtmain_p2_car_record;
    crt_memcpy(dst, (int)g_gtmain_replay_ghost_car_spec, 0x60);
    v2 = *(unsigned short *)dst;
    v3 = *(unsigned short *)&g_gtmain_replay_ghost_car_flags;
    *(char *)&g_gtmain_entry1_grid_slot = 0;
    *(short *)&g_gtmain_entry1_car_id = v3;
    *(char *)&g_gtmain_entry1_car_color = (char)((unsigned int)v2 >> 0xc);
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

extern unsigned short k_gtmain_car_vram_tex_slots[];
extern unsigned short k_gtmain_car_vram_clut_coords[];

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

/* The car model's dimensions: front scaled by 2^(shift - 12). */

struct CarSize {
    unsigned char lead_padding[0x48];
    short front;
    short pad4a;
    short shift;
    short size;
};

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
