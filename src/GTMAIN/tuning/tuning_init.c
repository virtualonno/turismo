#include "../gtmain_internal.h"
#include "../gtmain_data_externs.h"


int tuning_init(void)
{
    g_gtmain_tuning_active_flag = 1;
    g_gtmain_tuning_transition_timer[0] = 24;
    return 0;
}
