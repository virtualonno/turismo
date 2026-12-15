#include "gtmain_internal.h"

struct TuneGroupMenu;
extern struct TuneGroupMenu g_tune_group_0, g_tune_group_1, g_tune_group_2, g_tune_group_3;
#if GT_LOCALE_JP
void *tune_group_menus[4] = {
    &g_tune_group_0, &g_tune_group_1, &g_tune_group_2, &g_tune_group_3,
};
#else
extern void *tune_group_menus[];
#endif

int tune_group_menu(int group)
{
    return ((int *)tune_group_menus)[group];
}
