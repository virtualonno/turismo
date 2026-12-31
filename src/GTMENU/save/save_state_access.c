#include "gt_config.h"
#include "../garage_save.h"
#include "../gtmenu_internal.h"
#include "../gtmenu_domain_decls.h"
#include "gt_crt.h"
#include "../gtmenu_data_externs.h"


int credits_get(void)
{
    return g_gtmenu_player_credits;
}

void credits_set(int credits)
{
    g_gtmenu_player_credits = credits;
}

struct LicenseResults {
    char tests[7];
    unsigned char award;
};

struct LicenseResultsPlayerState {
    unsigned char gtos_spu_head[0x40];
    int elapsed_seconds;
    int credits;
    int game_day;
    char pad_0[0xc];
    short current_car;
    short count;
    int car_prices[100];
    GarageCar cars[100];
    unsigned char owned_parts[0x428];
    struct LicenseResults class_b;
    struct LicenseResults class_a;
    struct LicenseResults class_ia;
};

enum {
    LIC_RES_CLASS_B = 1,
    LIC_RES_CLASS_A = 2,
    LIC_RES_CLASS_IA = 3
};

char *license_get_results(int idx)
{
    struct LicenseResultsPlayerState *p = (struct LicenseResultsPlayerState *)g_gtmenu_gtos_player_state;
    char *res = 0;

    switch (idx) {
    case LIC_RES_CLASS_B:
        res = p->class_b.tests;
        break;
    case LIC_RES_CLASS_A:
        res = p->class_a.tests;
        break;
    case LIC_RES_CLASS_IA:
        res = p->class_ia.tests;
        break;
    }
    return res;
}

enum {
    LIC_AWARD_TIER_B = 1,
    LIC_AWARD_TIER_A = 2,
    LIC_AWARD_TIER_IA = 3
};

int license_get_award(int idx)
{
    struct LicenseResultsPlayerState *p = (struct LicenseResultsPlayerState *)g_gtmenu_gtos_player_state;
    int res = 0;

    switch (idx) {
    case LIC_AWARD_TIER_B:
        res = p->class_b.award;
        break;
    case LIC_AWARD_TIER_A:
        res = p->class_a.award;
        break;
    case LIC_AWARD_TIER_IA:
        res = p->class_ia.award;
        break;
    }
    return res;
}

int license_all_tests_passed(int license_id)
{
    int ret;
    int cnt;
    struct LicenseResultsPlayerState *base;
    char *p;
    int i;

    ret = 1;
    cnt = 1;
    base = (struct LicenseResultsPlayerState *)g_gtmenu_gtos_player_state;
    p = 0;
    switch (license_id) {
    case LIC_AWARD_TIER_B:
        cnt = 7;
        p = base->class_b.tests;
        break;
    case LIC_AWARD_TIER_A:
        cnt = 7;
        p = base->class_a.tests;
        break;
    case LIC_AWARD_TIER_IA:
        cnt = 7;
        p = base->class_ia.tests;
        break;
    }
    for (i = 0; ret != 0 && i < cnt; i++) {
        /* Original: callers only pass LIC_AWARD_TIER_B, A, or IA. */
        if (p[i] == 0) {
            ret = 0;
        }
    }
    return ret;
}

enum {
    LIC_TIER_B = 2,
    LIC_TIER_A = 3,
    LIC_TIER_IA = 4
};

int license_has_tier(int idx)
{
    struct LicenseResultsPlayerState *p = (struct LicenseResultsPlayerState *)g_gtmenu_gtos_player_state;
    int v;

    switch (idx) {
    case LIC_TIER_B:
        v = p->class_b.award;
        break;
    case LIC_TIER_A:
        v = p->class_a.award;
        break;
    case LIC_TIER_IA:
        v = p->class_ia.award;
        break;
    default:
        v = 1;
        break;
    }
    return v != 0;
}

/* Cup results: the result byte recorded for a cup. */

int get_race_trophy(int cup)
{
    return g_gtmenu_cup_results[cup];
}

void gtmenu_set_return_mode(int return_mode)
{
    *(short *)&g_gtmenu_return_entry_mode = return_mode;
}


static int save_get_tail_buf(void)
{
    return (int)g_gtmenu_player_records_tail;
}

/* Turns each garage car's code back from its stored form on the card. */

void save_unpack_car_ids(GarageSave *save)
{
    int i;

    for (i = 0; i < save->count; i++) {
        save->cars[i].code--;
    }
}

#if !GT_LOCALE_US

void save_load_buffer(int save_buf)
{
    int payload;

    payload = (int)g_gtmenu_save_payload;
    crt_memcpy(payload, save_buf, 0x6ba8);
    save_unpack_car_ids(payload);
}
#endif
