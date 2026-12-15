#include "gt_config.h"
#if GT_LOCALE_WEST
#include "choice.h"

#if GT_LOCALE_EU
extern char g_gtos_eu_mc_op_allow_cancel;
#define MC_ALLOW_CANCEL g_gtos_eu_mc_op_allow_cancel
#else
extern char g_gtos_us_mc_op_allow_cancel;
#define MC_ALLOW_CANCEL g_gtos_us_mc_op_allow_cancel
#endif

/* Memory card prompts: a choice's input, -2 (cancel) only where the operation allows it. */
int mc_choice_input(unsigned short *pad, Choice *dialog)
{
    int ret = -1;
    int result = choice_input_gtos(dialog, (struct PadState *)pad);

    if (result == -2) {
        if (MC_ALLOW_CANCEL != 0) {
            ret = -2;
        }
    } else if (result != -1) {
        ret = result;
    }
    return ret;
}
#endif
