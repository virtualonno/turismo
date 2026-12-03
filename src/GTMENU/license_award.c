#include "gtmenu_internal.h"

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
