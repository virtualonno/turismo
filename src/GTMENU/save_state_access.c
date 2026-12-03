#include "garage_save.h"
#include "gtmenu_internal.h"

extern int g_gtmenu_player_credits;

int credits_get(void)
{
    return g_gtmenu_player_credits;
}

void credits_set(int credits)
{
    g_gtmenu_player_credits = credits;
}

struct LicenseResultsPlayerState {
    char pad[11156];
    char a[8];
    char b[8];
    char c[8];
};

enum {
    LIC_RES_CLASS_B = 1,
    LIC_RES_CLASS_A = 2,
    LIC_RES_CLASS_IA = 3
};

char *license_get_results(int idx)
{
    struct LicenseResultsPlayerState *p = &g_gtmenu_gtos_player_state;
    char *res = 0;

    switch (idx) {
    case LIC_RES_CLASS_B:
        res = p->a;
        break;
    case LIC_RES_CLASS_A:
        res = p->b;
        break;
    case LIC_RES_CLASS_IA:
        res = p->c;
        break;
    }
    return res;
}

struct LicenseAwardSlot {
    char pad[7];
    unsigned char val;
};
struct LicenseAwardPlayerState {
    char pad[11156];
    struct LicenseAwardSlot a;
    struct LicenseAwardSlot b;
    struct LicenseAwardSlot c;
};

enum {
    LIC_AWARD_TIER_B = 1,
    LIC_AWARD_TIER_A = 2,
    LIC_AWARD_TIER_IA = 3
};

int license_get_award(int idx)
{
    struct LicenseAwardPlayerState *p = &g_gtmenu_gtos_player_state;
    int res = 0;

    switch (idx) {
    case LIC_AWARD_TIER_B:
        res = p->a.val;
        break;
    case LIC_AWARD_TIER_A:
        res = p->b.val;
        break;
    case LIC_AWARD_TIER_IA:
        res = p->c.val;
        break;
    }
    return res;
}

int license_all_tests_passed(int license_id)
{
    int ret;
    int cnt;
    char *base;
    char *p;
    int i;

    ret = 1;
    cnt = 1;
    base = g_gtmenu_gtos_player_state;
    p = 0;
    switch (license_id) {
    case LIC_AWARD_TIER_B:
        cnt = 7;
        p = base + 11156;
        break;
    case LIC_AWARD_TIER_A:
        cnt = 7;
        p = base + 11164;
        break;
    case LIC_AWARD_TIER_IA:
        cnt = 7;
        p = base + 11172;
        break;
    }
    for (i = 0; ret != 0 && i < cnt; i++) {
        if (p[i] == 0) {
            ret = 0;
        }
    }
    return ret;
}

struct LicenseTierEntry {
    char pad[7];
    unsigned char val;
};
struct LicenseTierPlayerState {
    char pad[11156];
    struct LicenseTierEntry a;
    struct LicenseTierEntry b;
    struct LicenseTierEntry c;
};

enum {
    LIC_TIER_B = 2,
    LIC_TIER_A = 3,
    LIC_TIER_IA = 4
};

int license_has_tier(int idx)
{
    struct LicenseTierPlayerState *p = &g_gtmenu_gtos_player_state;
    int v;

    switch (idx) {
    case LIC_TIER_B:
        v = p->a.val;
        break;
    case LIC_TIER_A:
        v = p->b.val;
        break;
    case LIC_TIER_IA:
        v = p->c.val;
        break;
    default:
        v = 1;
        break;
    }
    return v != 0;
}

/* Cup results: the result byte recorded for a cup. */
extern unsigned char g_gtmenu_cup_results[];

int get_race_trophy(int cup)
{
    return g_gtmenu_cup_results[cup];
}

void gtmenu_set_return_mode(int return_mode)
{
    *(short *)&g_gtmenu_return_entry_mode = return_mode;
}

extern char g_gtmenu_player_records_tail[];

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

#ifndef VERSION_US
extern char g_gtmenu_save_payload[];
void save_unpack_car_ids(GarageSave *save);
void *crt_memcpy(void *dst, const void *src, unsigned int n);

void save_load_buffer(int save_buf)
{
    int payload;

    payload = (int)g_gtmenu_save_payload;
    crt_memcpy(payload, save_buf, 0x6ba8);
    save_unpack_car_ids(payload);
}
#endif
