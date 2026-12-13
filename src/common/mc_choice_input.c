#include "choice.h"

#ifdef PROGRAM_GTOS
int choice_input_gtos(signed char *state, unsigned short *pad);
#define allow_cancel g_gtos_mc_op_allow_cancel
#else
#define allow_cancel g_gtmain_mc_choice_allow_cancel
#endif

/* Ignore a cancel press while the current memory-card operation forbids it. */
int mc_choice_input(unsigned short *pad, Choice *choice)
{
    int ret = -1;
#ifdef PROGRAM_GTOS
    int result = choice_input_gtos((signed char *)choice, pad);
#else
    int result = choice_input(choice, pad);
#endif

    if (result == -2) {
        if (allow_cancel != 0) {
            ret = -2;
        }
    } else if (result != -1) {
        ret = result;
    }
    return ret;
}
