#include "gtmenu_internal.h"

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
