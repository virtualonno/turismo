#include "gt_config.h"
#include "screens/choice.h"

#if GT_PROG_GTOS
#define MC_ALLOW_CANCEL g_gtos_mc_op_allow_cancel
#else
#define MC_ALLOW_CANCEL g_gtmain_mc_choice_allow_cancel
#endif

/* Ignore a cancel press while the current memory-card operation forbids it. */
int mc_choice_input(unsigned short *pad, Choice *choice)
{
    int ret = -1;
#if GT_PROG_GTOS
    int result = choice_input_gtos(choice, (struct PadState *)pad);
#else
    int result = choice_input(choice, pad);
#endif

    if (result == -2) {
        if (MC_ALLOW_CANCEL != 0) {
            ret = -2;
        }
    } else if (result != -1) {
        ret = result;
    }
    return ret;
}
