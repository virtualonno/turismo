#include "gtmenu_internal.h"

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
