/* Memory-card prompt input: the prompt's choice, cancellable only when the
   current card operation allows it. */
#include "choice.h"
#include "gtmain_internal.h"

int mc_choice_input(unsigned short *pad, Choice *choice)
{
    int ret = -1;
    int res = choice_input(choice, pad);

    if (res == -2) {
        if (g_gtmain_mc_choice_allow_cancel != 0) {
            ret = -2;
        }
    } else if (res != -1) {
        ret = res;
    }
    return ret;
}
