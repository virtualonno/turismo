#ifdef VERSION_EU
#include "choice.h"
extern char g_gtos_eu_mc_op_allow_cancel;
int choice_input_gtos(signed char *state, unsigned short *pad);

int mc_choice_input(unsigned short *pad, Choice *dialog)
{
    int ret = -1;
    int result = choice_input_gtos((signed char *)dialog, pad);

    if (result == -2) {
        if (g_gtos_eu_mc_op_allow_cancel != 0) {
            ret = -2;
        }
    } else if (result != -1) {
        ret = result;
    }
    return ret;
}
#endif

/* Memory card prompts: a choice's input, -2 (cancel) only where the operation allows it. */
#ifdef VERSION_US
#include "choice.h"

extern char g_gtos_us_mc_op_allow_cancel;
int choice_input_gtos(signed char *state, unsigned short *pad);

int mc_choice_input(unsigned short *pad, Choice *choice)
{
    int result = -1;
    int status = choice_input_gtos((signed char *)choice, pad);
    if (status == -2) {
        if (g_gtos_us_mc_op_allow_cancel)
            result = -2;
    } else if (status != result) {
        result = status;
    }
    return result;
}
#endif
